#include "sensor_manager.h"
#include "ds18b20.h"
#include "dht11.h"
#include "acs712.h"
#include "voltage_sensor.h"
#include "mpu6050.h"
#include "relay.h"

static SensorData current_data;

void sensor_manager_init(void) {
  // Clear structure memory
  memset(&current_data, 0, sizeof(current_data));
  
  // Init sub-drivers
  ds18b20_init();
  dht11_init();
  acs712_init();
  voltage_sensor_init();
  mpu6050_init();
}

void sensor_manager_update(void) {
  static uint32_t last_temp_poll = 0;
  static uint32_t last_current_poll = 0;
  uint32_t now = millis();

  // 1. Poll slow-moving temperature/humidity sensors at 1Hz
  if (now - last_temp_poll >= 1000 || last_temp_poll == 0) {
    float t_ds = ds18b20_read_temp();
    if (t_ds != DS18B20_ERROR_VAL) {
      current_data.transformer_temp = t_ds;
    }
    ds18b20_request_temp(); // Request new conversion for next read cycle

    float t_dht = 0.0f, h_dht = 0.0f;
    if (dht11_read(t_dht, h_dht)) {
      current_data.ambient_temp = t_dht;
      current_data.humidity = h_dht;
    }
    last_temp_poll = now;
  }

  // 2. Poll currents at 10Hz (every 100ms) with True RMS extraction
  if (now - last_current_poll >= 100 || last_current_poll == 0) {
    float c_r = 0.0f, c_y = 0.0f, c_b = 0.0f;
    acs712_read_currents(c_r, c_y, c_b); // Always poll physical sensor
    current_data.current_r = CurrentSensor_GetPhaseCurrent(PHASE_R);
    current_data.current_y = CurrentSensor_GetPhaseCurrent(PHASE_Y);
    current_data.current_b = CurrentSensor_GetPhaseCurrent(PHASE_B);
    last_current_poll = now;
  }

  // 3. Poll phase voltages at 10Hz (every 100ms)
  static uint32_t last_voltage_poll = 0;
  if (now - last_voltage_poll >= 100 || last_voltage_poll == 0) {
    float v_r = 0.0f, v_y = 0.0f, v_b = 0.0f;
    voltage_sensor_read(v_r, v_y, v_b); // Always poll hardware (updates last_measured fallback)
    current_data.voltage_r = VoltageSensor_GetPhaseVoltage(PHASE_R);
    current_data.voltage_y = VoltageSensor_GetPhaseVoltage(PHASE_Y);
    current_data.voltage_b = VoltageSensor_GetPhaseVoltage(PHASE_B);
    last_voltage_poll = now;
  }

  // 4. Poll accelerometer and gyroscope (high-speed: every loop cycle)
  float ax = 0.0f, ay = 0.0f, az = 0.0f;
  float gx = 0.0f, gy = 0.0f, gz = 0.0f;
  
  static bool mpu_initialized = false;
  static uint32_t last_mpu_init_attempt = 0;
  
  if (!mpu_initialized) {
    if (now - last_mpu_init_attempt >= 1000 || last_mpu_init_attempt == 0) {
      mpu_initialized = mpu6050_init();
      last_mpu_init_attempt = now;
    }
  }
  
  if (mpu_initialized) {
    if (mpu6050_read(ax, ay, az, gx, gy, gz)) {
      current_data.accel_x = ax;
      current_data.accel_y = ay;
      current_data.accel_z = az;
      current_data.gyro_x = gx;
      current_data.gyro_y = gy;
      current_data.gyro_z = gz;
    } else {
      // Mark as uninitialized so it retries connection next cycle
      mpu_initialized = false;
      current_data.accel_x = 0.0f;
      current_data.accel_y = 0.0f;
      current_data.accel_z = 0.0f;
      current_data.gyro_x = 0.0f;
      current_data.gyro_y = 0.0f;
      current_data.gyro_z = 0.0f;
    }
  } else {
    current_data.accel_x = 0.0f;
    current_data.accel_y = 0.0f;
    current_data.accel_z = 0.0f;
    current_data.gyro_x = 0.0f;
    current_data.gyro_y = 0.0f;
    current_data.gyro_z = 0.0f;
  }

  // 4. Mirror relay states directly from hardware pins
  current_data.relay_r = relay_get_state(PHASE_R);
  current_data.relay_y = relay_get_state(PHASE_Y);
  current_data.relay_b = relay_get_state(PHASE_B);

  // 5. Update timestamp (seconds since boot)
  current_data.timestamp = millis() / 1000;
}

void sensor_manager_get_data(SensorData &data) {
  data = current_data;
}
