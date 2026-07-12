#ifndef __MPU6050_DRIVER_H__
#define __MPU6050_DRIVER_H__

#include <Arduino.h>
#include <Wire.h>

// MPU6050 Register Mappings
#define MPU6050_I2C_ADDR         0x68
#define MPU6050_REG_SMPLRT_DIV   0x19
#define MPU6050_REG_CONFIG       0x1A
#define MPU6050_REG_GYRO_CONFIG  0x1B
#define MPU6050_REG_ACCEL_CONFIG 0x1C
#define MPU6050_REG_ACCEL_XOUT_H 0x3B
#define MPU6050_REG_GYRO_XOUT_H  0x43
#define MPU6050_REG_PWR_MGMT_1   0x6B

// Scale factors for raw readings
#define ACCEL_SCALE              16384.0f // ±2g sensitivity LSB/g
#define GYRO_SCALE               131.0f   // ±250dps sensitivity LSB/(deg/s)

// Driver APIs
bool mpu6050_init(void);
bool mpu6050_read(float &ax, float &ay, float &az, float &gx, float &gy, float &gz);

#endif /* __MPU6050_DRIVER_H__ */
