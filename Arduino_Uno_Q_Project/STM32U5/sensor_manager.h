#ifndef __SENSOR_MANAGER_H__
#define __SENSOR_MANAGER_H__

#include <Arduino.h>

// Unified structure for storing all measurements
typedef struct
{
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
} SensorData;

// Initialize all sensor pins and hardware drivers
void sensor_manager_init(void);

// Update routine to poll sensors at their respective sampling intervals
void sensor_manager_update(void);

// Retrieve a copy of the latest aggregated measurements
void sensor_manager_get_data(SensorData &data);

#endif /* __SENSOR_MANAGER_H__ */
