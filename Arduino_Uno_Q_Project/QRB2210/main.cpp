#include <iostream>
#include <string>
#include <unistd.h>
#include <cstdint>
#include <signal.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <cmath>
#include "rpc_client.h"
#include "mqtt_client.h"
#include "json_serializer.h"
#include "network_manager.h"
#include "command_handler.h"
#include "logger.h"

#define BROKER_HOST       "86222ae820ab4186a1ee8208d20a4698.s1.eu.hivemq.cloud"
#define BROKER_URL        "ssl://86222ae820ab4186a1ee8208d20a4698.s1.eu.hivemq.cloud:8883"
#define CLIENT_ID         "transformer_device_001_board"
#define USERNAME          "uno_q_device"
#define PASSWORD          "merylmeryl"

// Target MQTT topics matching specification
#define TOPIC_SENSORS     "transformer/device001/sensors"
#define TOPIC_STATUS      "transformer/device001/status"
#define TOPIC_EVENTS      "transformer/device001/events"
#define TOPIC_HEARTBEAT   "transformer/device001/heartbeat"
#define TOPIC_COMMANDS    "transformer/device001/commands"

static volatile int keep_running = 1;

static void signal_handler(int sig) {
    std::cout << "\n[SYSTEM] Received shutdown signal (" << sig << "). Exiting..." << std::endl;
    keep_running = 0;
}

// Queries the local Python AI microservice for health state evaluation
static int Query_AI_Model(const MPU_SensorData &data, float vibration) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return 0; // Default to HEALTH_NORMAL

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(50005);
    
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        close(sock);
        return 0;
    }

    // Set connection timeout (100ms) to keep daemon responsive
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 100000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof(tv));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof(tv));

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "[SYSTEM] Socket connection failed to 127.0.0.1:50005, errno: " << errno << " (" << strerror(errno) << ")" << std::endl;
        close(sock);
        return 0; // Fallback to HEALTH_NORMAL if offline
    }

    char buffer[256];
    snprintf(buffer, sizeof(buffer), "%.3f,%.3f,%.3f,%.2f,%.2f,%.2f,%.4f\n",
             data.current_r, data.current_y, data.current_b,
             data.transformer_temp, data.ambient_temp, data.humidity,
             vibration);

    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        std::cerr << "[SYSTEM] Socket send failed, errno: " << errno << " (" << strerror(errno) << ")" << std::endl;
        close(sock);
        return 0;
    }

    memset(buffer, 0, sizeof(buffer));
    ssize_t bytes_received = recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (bytes_received < 0) {
        std::cerr << "[SYSTEM] Socket recv failed, errno: " << errno << " (" << strerror(errno) << ")" << std::endl;
        close(sock);
        return 0;
    } else if (bytes_received == 0) {
        std::cerr << "[SYSTEM] Socket recv returned 0 (connection closed by peer)" << std::endl;
        close(sock);
        return 0;
    }

    close(sock);
    try {
        return std::stoi(buffer);
    } catch (...) {
        std::cerr << "[SYSTEM] Socket parse failed for response: '" << buffer << "'" << std::endl;
        return 0;
    }
}

int main() {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    std::cout << "[SYSTEM] Initializing Modular Transformer Protection & Telemetry..." << std::endl;

    // 1. Check local RPC bridge socket
    bool rpc_online = RPC_Init();
    if (!rpc_online) {
        std::cerr << "[SYSTEM] WARNING: RPC Bridge Socket not found at startup. Will retry." << std::endl;
    }

    // 2. Initialize and connect MQTT client
    if (!MQTT_Init(BROKER_URL, CLIENT_ID, USERNAME, PASSWORD, "")) {
        std::cerr << "[SYSTEM] ERROR: Failed to initialize MQTT client!" << std::endl;
        return 1;
    }

    bool mqtt_connected = MQTT_Connect();

    // 3. Subscribe to command topic
    if (mqtt_connected) {
        std::cout << "[SYSTEM] Subscribing to topic: " << TOPIC_COMMANDS << "..." << std::endl;
        MQTT_Subscribe(TOPIC_COMMANDS, Command_HandleIncoming);
        std::cout << "[SYSTEM] Publishing online status..." << std::endl;
        std::string status_json = Serialize_SystemStatus(CLIENT_ID, true);
        MQTT_Publish(TOPIC_STATUS, status_json);
        std::cout << "[SYSTEM] Startup MQTT configuration completed." << std::endl;
    }

    uint32_t loop_count = 0;
    bool last_relay_r = true, last_relay_y = true, last_relay_b = true;

    while (keep_running) {
        // A. Verify Wi-Fi network and MQTT connection (Disabled to prevent blocking DNS calls at venues)
        /*
        if (loop_count % 10 == 0) { // Check DNS every 10s
            if (!Network_CheckConnectivity(BROKER_HOST)) {
                Network_ResetInterface();
            }
        }
        */

        if (!MQTT_IsConnected()) {
            std::cout << "[MQTT] Connection dropped. Retrying..." << std::endl;
            mqtt_connected = MQTT_Connect();
            if (mqtt_connected) {
                MQTT_Subscribe(TOPIC_COMMANDS, Command_HandleIncoming);
            }
        } else {
            mqtt_connected = true;
        }

        // B. Fetch data from STM32 over RPC
        MPU_SensorData data = {0};
        rpc_online = RPC_GetSensorData(data);
        int health_state = -1;

        if (rpc_online) {
            // Calculate vibration magnitude from 3-axis accelerometer readings
            float total_acc = std::sqrt(data.accel_x * data.accel_x + 
                                       data.accel_y * data.accel_y + 
                                       data.accel_z * data.accel_z);
            float vibration = std::abs(total_acc - 1.0f); // Deviation from gravity (1.0g at rest)

            // Query local Python AI microservice for health state recommendation
            health_state = Query_AI_Model(data, vibration);

            // Send recommendation back to STM32 safety protection controller via RPC
            RPC_SetHealthState(health_state);
            
            // C. Detect and publish relay trip event details
            if (loop_count > 0) {
                if (last_relay_r && !data.relay_r) {
                    std::string ev = Serialize_Event(CLIENT_ID, "TRIP", "Phase R relay tripped! Current=" + std::to_string(data.current_r) + "A");
                    MQTT_Publish(TOPIC_EVENTS, ev);
                }
                if (last_relay_y && !data.relay_y) {
                    std::string ev = Serialize_Event(CLIENT_ID, "TRIP", "Phase Y relay tripped! Current=" + std::to_string(data.current_y) + "A");
                    MQTT_Publish(TOPIC_EVENTS, ev);
                }
                if (last_relay_b && !data.relay_b) {
                    std::string ev = Serialize_Event(CLIENT_ID, "TRIP", "Phase B relay tripped! Current=" + std::to_string(data.current_b) + "A");
                    MQTT_Publish(TOPIC_EVENTS, ev);
                }
            }
            last_relay_r = data.relay_r;
            last_relay_y = data.relay_y;
            last_relay_b = data.relay_b;

            // D. Serialize and publish sensor data to MQTT
            std::string telemetry_json = Serialize_SensorData(CLIENT_ID, data, health_state);
            MQTT_Publish(TOPIC_SENSORS, telemetry_json);
        } else {
            std::cerr << "[SYSTEM] ERROR: Failed to poll STM32 via RPC bridge." << std::endl;
        }

        // E. Print report to MPU standard output
        Logger_PrintReport(data, health_state, mqtt_connected, rpc_online);

        // F. Heartbeat message (every 5 seconds)
        if (loop_count % 5 == 0 && mqtt_connected) {
            std::string heartbeat_msg = "{\"device_id\":\"" + std::string(CLIENT_ID) + "\",\"status\":\"heartbeat\",\"uptime\":" + std::to_string(loop_count) + "}";
            MQTT_Publish(TOPIC_HEARTBEAT, heartbeat_msg);
        }

        loop_count++;
        sleep(1); // 1-second loop
    }

    // Publish offline status before clean exit
    if (MQTT_IsConnected()) {
        std::string status_json = Serialize_SystemStatus(CLIENT_ID, false);
        MQTT_Publish(TOPIC_STATUS, status_json);
    }

    MQTT_Disconnect();
    std::cout << "[SYSTEM] Shutdown complete." << std::endl;
    return 0;
}
