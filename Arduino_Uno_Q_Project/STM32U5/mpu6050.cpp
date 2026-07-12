#include "mpu6050.h"
#include <Wire.h>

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

bool mpu6050_init(void) {
  Wire.begin();
  
  // Wake up sensor (write 0x00 to PWR_MGMT_1)
  Wire.beginTransmission(MPU6050_I2C_ADDR);
  Wire.write(MPU6050_REG_PWR_MGMT_1);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;

  // Set sample rate divider (1kHz / (1 + 7) = 125Hz)
  Wire.beginTransmission(MPU6050_I2C_ADDR);
  Wire.write(MPU6050_REG_SMPLRT_DIV);
  Wire.write(0x07);
  if (Wire.endTransmission() != 0) return false;

  // Set Accelerometer Config (±2g range)
  Wire.beginTransmission(MPU6050_I2C_ADDR);
  Wire.write(MPU6050_REG_ACCEL_CONFIG);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;

  // Set Gyroscope Config (±250dps range)
  Wire.beginTransmission(MPU6050_I2C_ADDR);
  Wire.write(MPU6050_REG_GYRO_CONFIG);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;

  return true;
}

bool mpu6050_read(float &ax, float &ay, float &az, float &gx, float &gy, float &gz) {
  // Read Accelerometer (6 bytes starting from ACCEL_XOUT_H)
  Wire.beginTransmission(MPU6050_I2C_ADDR);
  Wire.write(MPU6050_REG_ACCEL_XOUT_H);
  if (Wire.endTransmission(false) != 0) return false;
  
  if (Wire.requestFrom(MPU6050_I2C_ADDR, 6) != 6) return false;
  int16_t raw_ax = (Wire.read() << 8) | Wire.read();
  int16_t raw_ay = (Wire.read() << 8) | Wire.read();
  int16_t raw_az = (Wire.read() << 8) | Wire.read();

  // Read Gyroscope (6 bytes starting from GYRO_XOUT_H)
  Wire.beginTransmission(MPU6050_I2C_ADDR);
  Wire.write(MPU6050_REG_GYRO_XOUT_H);
  if (Wire.endTransmission(false) != 0) return false;

  if (Wire.requestFrom(MPU6050_I2C_ADDR, 6) != 6) return false;
  int16_t raw_gx = (Wire.read() << 8) | Wire.read();
  int16_t raw_gy = (Wire.read() << 8) | Wire.read();
  int16_t raw_gz = (Wire.read() << 8) | Wire.read();

  // Convert raw readings to float values
  ax = (float)raw_ax / ACCEL_SCALE;
  ay = (float)raw_ay / ACCEL_SCALE;
  az = (float)raw_az / ACCEL_SCALE;

  gx = (float)raw_gx / GYRO_SCALE;
  gy = (float)raw_gy / GYRO_SCALE;
  gz = (float)raw_gz / GYRO_SCALE;

  return true;
}
