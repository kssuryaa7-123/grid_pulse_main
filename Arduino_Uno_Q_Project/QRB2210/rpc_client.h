#ifndef __RPC_CLIENT_H__
#define __RPC_CLIENT_H__

#include <string>
#include <cstdint>

// Structure mapping to STM32 SensorData
struct MPU_SensorData {
    float transformer_temp;
    float ambient_temp;
    float humidity;
    float current_r;
    float current_y;
    float current_b;
    float voltage_r;
    float voltage_y;
    float voltage_b;
    float accel_x;
    float accel_y;
    float accel_z;
    float gyro_x;
    float gyro_y;
    float gyro_z;
    bool relay_r;
    bool relay_y;
    bool relay_b;
    uint32_t timestamp;
};

// Initialize RPC subsystem
bool RPC_Init(void);

// Fetch data endpoints
bool RPC_GetSensorData(MPU_SensorData &data);
bool RPC_GetRelayStatus(bool &r, bool &y, bool &b);
int RPC_GetSystemHealth(void);

// Control endpoints
bool RPC_TripPhase(int phase);
bool RPC_ResetTrip(int phase);

// AI Health state placeholder endpoints
int RPC_GetHealthState(void);
bool RPC_SetHealthState(int state);

// Advanced bypass / threshold configuration endpoints
bool RPC_EnableProtection(bool enable);
bool RPC_IsProtectionEnabled(bool &enabled);
bool RPC_SetThreshold(int type, float limit);

#endif /* __RPC_CLIENT_H__ */
