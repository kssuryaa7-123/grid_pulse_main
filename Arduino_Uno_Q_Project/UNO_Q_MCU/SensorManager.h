#ifndef __SENSOR_MANAGER_H__
#define __SENSOR_MANAGER_H__

#include <Arduino.h>

// Unified struct for storing all measurements
struct SensorData {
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
  bool relay_r;
  bool relay_y;
  bool relay_b;
  uint32_t timestamp;
};

// DHT11 Pin
#define DHT_PIN               3  // Arduino Pin D3
#define DHT_TYPE              DHT11

// DS18B20 Pin
#define ONE_WIRE_BUS          2  // Arduino Pin D2

// ACS712 Analog Pins
#define CURRENT_PIN_R         A0
#define CURRENT_PIN_Y         A1
#define CURRENT_PIN_B         A2

// ACS712 calibration constants
#define ADC_VREF              3.3f
#define ADC_RESOLUTION        4095.0f
#define VOLTAGE_DIVIDER_SCALE 1.56f   // 5.6k top, 10k bottom -> (5.6+10)/10 = 1.56
#define ACS712_SENS_30A       0.066f  // 30A model sensitivity (Phase R & Y) in V/A
#define ACS712_SENS_20A       0.100f  // 20A model sensitivity (Phase B - Blue) in V/A

// APIs
void sensor_manager_init(void);
void sensor_manager_update(void);
void sensor_manager_get_data(SensorData &data);

#endif /* __SENSOR_MANAGER_H__ */
