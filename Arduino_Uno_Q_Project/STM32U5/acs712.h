#ifndef __ACS712_H__
#define __ACS712_H__

#include <Arduino.h>

// Initialize ACS712 parameters and moving average buffers
void acs712_init(void);

// Read all three phase currents using True AC RMS and a moving average filter
void acs712_read_currents(float &c_r, float &c_y, float &c_b);

// Simulation Mode Interface
void CurrentSensor_SetSimMode(bool active);
bool CurrentSensor_GetSimMode(void);
void CurrentSensor_SetSimCurrent(int phase, float current);
float CurrentSensor_GetPhaseCurrent(int phase);

#endif /* __ACS712_H__ */
