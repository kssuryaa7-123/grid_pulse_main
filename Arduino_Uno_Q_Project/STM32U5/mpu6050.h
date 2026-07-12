#ifndef __MPU6050_H__
#define __MPU6050_H__

#include <Arduino.h>

// Initialize MPU6050 configurations (wakes it up, sets ranges to ±2g and ±250dps)
bool mpu6050_init(void);

// Read 3-axis accelerometer (g) and 3-axis gyroscope (deg/s) values. Returns true if successful.
bool mpu6050_read(float &ax, float &ay, float &az, float &gx, float &gy, float &gz);

#endif /* __MPU6050_H__ */
