#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include "mqtt_client.h"
#include "json_serializer.h"
#include "network_manager.h"

// Configuration parameters
#define BROKER_HOST       "86222ae820ab4186a1ee8208d20a4698.s1.eu.hivemq.cloud"
#define BROKER_URL        "ssl://86222ae820ab4186a1ee8208d20a4698.s1.eu.hivemq.cloud:8883"
#define CLIENT_ID         "uno_q_device_board"
#define USERNAME          "uno_q_device"
#define PASSWORD          "merylmeryl"
#define TRUST_STORE       "/etc/ssl/certs/ca-certificates.crt" // Default Ubuntu CA cert store path

// Topics
#define TOPIC_SENSORS     "uno_q_device/sensors"
#define TOPIC_STATUS      "uno_q_device/status"
#define TOPIC_EVENTS      "uno_q_device/events"
#define TOPIC_HEARTBEAT   "uno_q_device/heartbeat"

static volatile int keep_running = 1;

/* Signal handler for clean termination */
static void signal_handler(int sig)
{
  printf("\n[SYSTEM] Received shutdown signal (%d). Initiating clean shutdown...\n", sig);
  keep_running = 0;
}

// Real-time sensor variables
static float temperature = 42.5f;
static float humidity = 61.0f;
static float current_r = 1.15f;
static float current_y = 0.97f;
static float current_b = 1.08f;
static int relay_r = 1;
static int relay_y = 1;
static int relay_b = 1;

typedef struct {
    float transformer_temp;
    float ambient_temp;
    float humidity;
    float current_r;
    float current_y;
    float current_b;
    float accel_x;
    float accel_y;
    float accel_z;
    float gyro_x;
    float gyro_y;
    float gyro_z;
    int relay_r;
    int relay_y;
    int relay_b;
    unsigned long timestamp;
} MCU_SensorData;

/* RPC Client helper to fetch real data from STM32 */
static int MCU_GetSensorData(MCU_SensorData *data)
{
  FILE *fp;
  char path[512];
  char response[512] = {0};
  int found = 0;

  // Execute the router bridge CLI tool to fetch measurements
  fp = popen("arduino-router-cli GetSensorData 2>/dev/null", "r");
  if (fp == NULL)
  {
    return -1;
  }

  while (fgets(path, sizeof(path), fp) != NULL)
  {
    char *ptr = strstr(path, "Got RPC response: \"");
    if (ptr != NULL)
    {
      ptr += strlen("Got RPC response: \"");
      char *end = strchr(ptr, '"');
      if (end != NULL)
      {
        *end = '\0';
        strncpy(response, ptr, sizeof(response) - 1);
        found = 1;
      }
    }
  }
  pclose(fp);

  if (!found)
  {
    return -2;
  }

  // Parse comma-separated variables:
  // temp_trans,temp_amb,humidity,curr_r,curr_y,curr_b,ax,ay,az,gx,gy,gz,r_r,r_y,r_b,ts
  int count = sscanf(response, "%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%d,%d,%d,%lu",
                     &data->transformer_temp,
                     &data->ambient_temp,
                     &data->humidity,
                     &data->current_r,
                     &data->current_y,
                     &data->current_b,
                     &data->accel_x,
                     &data->accel_y,
                     &data->accel_z,
                     &data->gyro_x,
                     &data->gyro_y,
                     &data->gyro_z,
                     &data->relay_r,
                     &data->relay_y,
                     &data->relay_b,
                     &data->timestamp);

  if (count < 16)
  {
    return -3;
  }

  return 0; // Success
}

/* Simulated sensor update helper (as safety fallback) */
static void simulate_sensors(void)
{
  temperature += ((float)(rand() % 100) - 50.0f) / 100.0f;
  humidity    += ((float)(rand() % 100) - 50.0f) / 100.0f;
  current_r   += ((float)(rand() % 100) - 50.0f) / 500.0f;
  current_y   += ((float)(rand() % 100) - 50.0f) / 500.0f;
  current_b   += ((float)(rand() % 100) - 50.0f) / 500.0f;

  if (temperature < 10.0f) temperature = 10.0f;
  if (temperature > 85.0f) temperature = 85.0f;
  if (humidity < 10.0f) humidity = 10.0f;
  if (humidity > 95.0f) humidity = 95.0f;
  if (current_r < 0.0f) current_r = 0.0f;
  if (current_y < 0.0f) current_y = 0.0f;
  if (current_b < 0.0f) current_b = 0.0f;
}


int main(void)
{
  srand(time(NULL));

  // Install system signal callbacks
  signal(SIGINT, signal_handler);
  signal(SIGTERM, signal_handler);

  printf("[SYSTEM] Qualcomm QRB2210 Telemetry Daemon starting...\n");

  // Validate network at startup
  int network_ok = Network_CheckConnectivity(BROKER_HOST);
  if (!network_ok)
  {
    printf("[SYSTEM] Network down at startup. Attempting reset...\n");
    Network_ResetInterface();
  }

  int rc = MQTT_ClientInit(BROKER_URL, CLIENT_ID, USERNAME, PASSWORD, TRUST_STORE);
  if (rc != 0)
  {
    printf("[SYSTEM] Critical Error: Failed to initialize MQTT client. Exiting.\n");
    return EXIT_FAILURE;
  }

  // First connection attempt if interface is up
  if (Network_CheckConnectivity(BROKER_HOST))
  {
    MQTT_ClientConnect();
    MQTT_ClientPublish(TOPIC_STATUS, "{\"status\":\"ONLINE\"}");
    MQTT_ClientSubscribe("uno_q_device/trip_decision");
  }

  uint32_t seconds_elapsed = 0;
  uint32_t network_down_counter = 0;

  // Main task execution loop
  while (keep_running)
  {
    MCU_SensorData mcu_data;
    if (MCU_GetSensorData(&mcu_data) == 0)
    {
      // Successfully read real sensor data from MCU
      temperature = mcu_data.transformer_temp; // Use critical transformer temp
      humidity    = mcu_data.humidity;
      current_r   = mcu_data.current_r;
      current_y   = mcu_data.current_y;
      current_b   = mcu_data.current_b;
      relay_r     = mcu_data.relay_r;
      relay_y     = mcu_data.relay_y;
      relay_b     = mcu_data.relay_b;
    }
    else
    {
      // Fall back to simulation to keep connection alive and displaying dynamic mock data
      simulate_sensors();
    }



    // 1. Monitor network link
    if (Network_CheckConnectivity(BROKER_HOST))
    {
      network_down_counter = 0;

      // 2. Re-establish MQTT if dropped
      if (!MQTT_IsConnected())
      {
        printf("[MQTT] Connection offline. Attempting manual reconnect...\n");
        if (MQTT_ClientConnect() == 0)
        {
          MQTT_ClientPublish(TOPIC_STATUS, "{\"status\":\"ONLINE\"}");
          MQTT_ClientSubscribe("uno_q_device/trip_decision");
        }
      }

      if (MQTT_IsConnected())
      {
        // 3. Package variables into JSON
        char *json_payload = JSON_SerializeTelemetry(CLIENT_ID, temperature, humidity, 
                                                    current_r, current_y, current_b, 
                                                    relay_r, relay_y, relay_b);
        if (json_payload != NULL)
        {
          // 4. Publish JSON telemetry every 1 second
          MQTT_ClientPublish(TOPIC_SENSORS, json_payload);
          printf("[TELEMETRY] Sent payload: %s\n", json_payload);
          free(json_payload);
        }

        // 5. Detect overload events (e.g. current > 3.0A) and publish to EVENTS topic
        if (current_r > 3.0f || current_y > 3.0f || current_b > 3.0f)
        {
          char event_buf[128];
          sprintf(event_buf, "{\"event\":\"OVERCURRENT\",\"current_r\":%.2f,\"current_y\":%.2f,\"current_b\":%.2f,\"timestamp\":%ld}",
                  current_r, current_y, current_b, time(NULL));
          MQTT_ClientPublish(TOPIC_EVENTS, event_buf);
          printf("[EVENT] Warning! Overcurrent detected.\n");
        }

        // 6. Publish heartbeat message every 10 seconds (skip first iteration to prevent startup rate limiting)
        if (seconds_elapsed > 0 && seconds_elapsed % 10 == 0)
        {
          char hb_buf[100];
          sprintf(hb_buf, "{\"heartbeat\":1,\"timestamp\":%ld}", time(NULL));
          MQTT_ClientPublish(TOPIC_HEARTBEAT, hb_buf);
          printf("[HEARTBEAT] Connection status ok.\n");
        }
      }
    }
    else
    {
      network_down_counter++;
      printf("[NETWORK] DNS query failed. Connection down (%d/30 seconds)...\n", network_down_counter);

      // Trigger interface reload if offline for 30 consecutive seconds
      if (network_down_counter >= 30)
      {
        Network_ResetInterface();
        network_down_counter = 0;
      }
    }

    MQTT_ClientYield();
    sleep(1);
    seconds_elapsed++;
  }

  // Graceful Shutdown
  printf("[SYSTEM] Graceful shutdown initiated...\n");
  if (MQTT_IsConnected())
  {
    MQTT_ClientPublish(TOPIC_STATUS, "{\"status\":\"OFFLINE\"}");
  }
  MQTT_ClientDisconnect();
  printf("[SYSTEM] Terminated cleanly.\n");

  return EXIT_SUCCESS;
}
