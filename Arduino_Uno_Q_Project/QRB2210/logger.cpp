#include "logger.h"
#include <iostream>

void Logger_PrintReport(const MPU_SensorData &data, int health_state, bool mqtt_connected, bool rpc_connected) {
    std::cout << "\n[MPU LOG REPORT] --------------------------------" << std::endl;
    std::cout << "Timestamp:       " << data.timestamp << " s" << std::endl;
    std::cout << "MQTT Connection: " << (mqtt_connected ? "CONNECTED" : "DISCONNECTED") << std::endl;
    std::cout << "RPC Bridge:      " << (rpc_connected ? "ONLINE" : "OFFLINE") << std::endl;
    
    if (rpc_connected) {
        std::cout << "Transformer Temp:" << data.transformer_temp << " C" << std::endl;
        std::cout << "Ambient Temp:    " << data.ambient_temp << " C" << std::endl;
        std::cout << "Humidity:        " << data.humidity << " %" << std::endl;
        std::cout << "Phase Currents:  R=" << data.current_r << "A, Y=" << data.current_y << "A, B=" << data.current_b << "A" << std::endl;
        std::cout << "Vibration Accel: X=" << data.accel_x << ", Y=" << data.accel_y << ", Z=" << data.accel_z << " g" << std::endl;
        std::cout << "Relays Status:   R=" << (data.relay_r ? "ON" : "TRIPPED") 
                  << ", Y=" << (data.relay_y ? "ON" : "TRIPPED") 
                  << ", B=" << (data.relay_b ? "ON" : "TRIPPED") << std::endl;
        
        std::cout << "AI Health State: ";
        if (health_state == 0) std::cout << "NORMAL" << std::endl;
        else if (health_state == 1) std::cout << "KEEP MONITORING" << std::endl;
        else if (health_state == 2) std::cout << "SUSPECTED ANOMALY" << std::endl;
        else if (health_state == 3) std::cout << "RECOMMENDED TRIP" << std::endl;
        else std::cout << "UNKNOWN (" << health_state << ")" << std::endl;
    } else {
        std::cout << "Transformer data unavailable (RPC Link Offline)" << std::endl;
    }
    std::cout << "-------------------------------------------------" << std::endl;
}
