#ifndef __VOLTAGE_SENSOR_H__
#define __VOLTAGE_SENSOR_H__

#include <Arduino.h>

// Initialize voltage sensor module
void voltage_sensor_init(void);

// Read all three phase voltages from hardware ADC
void voltage_sensor_read(float &v_r, float &v_y, float &v_b);

// Simulation Mode Interface (mirrors acs712 pattern)
void VoltageSensor_SetSimMode(bool active);
bool VoltageSensor_GetSimMode(void);
void VoltageSensor_SetSimVoltage(int phase, float voltage);
float VoltageSensor_GetPhaseVoltage(int phase);

#endif /* __VOLTAGE_SENSOR_H__ */
