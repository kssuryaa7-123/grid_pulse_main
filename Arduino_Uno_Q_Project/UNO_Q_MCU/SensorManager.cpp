#include "SensorManager.h"
#include "MPU6050Driver.h"
#include "RelayController.h"
#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// Sensor Driver Instances
static DHT dht(DHT_PIN, DHT_TYPE);
static OneWire oneWire(ONE_WIRE_BUS);
static DallasTemperature ds18b20(&oneWire);

// Local cache of measurements
static SensorData current_data = {0};

// ACS712 zero-current voltage calibration values (nominally 2.5V)
static float zero_offset_r = 2.5f;
static float zero_offset_y = 2.5f;
static float zero_offset_b = 2.5f;

void sensor_manager_init(void) {
  // 1. Set STM32 ADC resolution to 12-bit (0-4095)
  analogReadResolution(12);

  // 2. Initialize drivers
  dht.begin();
  ds18b20.begin();
  ds18b20.setWaitForConversion(false); // Make DS18B20 reads non-blocking (asynchronous)
  mpu6050_init();

  // 3. Calibrate ACS712 zero-current offsets
  delay(100); // Wait for analog lines to settle
  uint32_t sum_r = 0, sum_y = 0, sum_b = 0;
  const int cal_samples = 100;
  
  for (int i = 0; i < cal_samples; i++) {
    sum_r += analogRead(CURRENT_PIN_R);
    sum_y += analogRead(CURRENT_PIN_Y);
    sum_b += analogRead(CURRENT_PIN_B);
    delay(5);
  }

  // Convert raw readings to voltage and scale back to pre-divider values
  zero_offset_r = ((float)sum_r / cal_samples / ADC_RESOLUTION) * ADC_VREF * VOLTAGE_DIVIDER_SCALE;
  zero_offset_y = ((float)sum_y / cal_samples / ADC_RESOLUTION) * ADC_VREF * VOLTAGE_DIVIDER_SCALE;
  zero_offset_b = ((float)sum_b / cal_samples / ADC_RESOLUTION) * ADC_VREF * VOLTAGE_DIVIDER_SCALE;
  
  // Start the first DS18B20 conversion
  ds18b20.requestTemperatures();
}

void sensor_manager_update(void) {
  static uint32_t last_temp_poll = 0;
  static uint32_t last_current_poll = 0;
  uint32_t now = millis();

  // Poll temperature and humidity sensors at 1Hz (they are slow-changing)
  if (now - last_temp_poll >= 1000) {
    // 1. Read DS18B20 Transformer Temperature (from the previous conversion request)
    float t_ds = ds18b20.getTempCByIndex(0);
    if (t_ds != DEVICE_DISCONNECTED_C && t_ds > -50.0f) {
      current_data.transformer_temp = t_ds;
    }
    // Request a new conversion for the next cycle
    ds18b20.requestTemperatures();

    // 2. Read DHT11 Ambient Temperature & Humidity (DHT11 sample rate limit is 1Hz)
    float t_dht = dht.readTemperature();
    float h_dht = dht.readHumidity();
    if (!isnan(t_dht)) current_data.ambient_temp = t_dht;
    if (!isnan(h_dht)) current_data.humidity = h_dht;

    last_temp_poll = now;
  }

  // 3. Poll current sensors at 10Hz (every 100ms) and calculate AC-coupled True RMS
  if (now - last_current_poll >= 100) {
    uint32_t start_rms = micros();
    float sum_r = 0.0f, sum_sq_r = 0.0f;
    float sum_y = 0.0f, sum_sq_y = 0.0f;
    float sum_b = 0.0f, sum_sq_b = 0.0f;
    uint32_t sample_count = 0;

    // Sample continuously over a 20ms window (one full 50Hz cycle)
    while (micros() - start_rms < 20000) {
      float v_r = ((float)analogRead(CURRENT_PIN_R) / ADC_RESOLUTION) * ADC_VREF * VOLTAGE_DIVIDER_SCALE;
      float v_y = ((float)analogRead(CURRENT_PIN_Y) / ADC_RESOLUTION) * ADC_VREF * VOLTAGE_DIVIDER_SCALE;
      float v_b = ((float)analogRead(CURRENT_PIN_B) / ADC_RESOLUTION) * ADC_VREF * VOLTAGE_DIVIDER_SCALE;

      sum_r += v_r;
      sum_sq_r += v_r * v_r;

      sum_y += v_y;
      sum_sq_y += v_y * v_y;

      sum_b += v_b;
      sum_sq_b += v_b * v_b;

      sample_count++;
      delayMicroseconds(200); // ~5kHz sampling rate
    }

    if (sample_count > 0) {
      // Calculate AC RMS voltage using statistical variance (removes DC component)
      float mean_r = sum_r / sample_count;
      float mean_sq_r = sum_sq_r / sample_count;
      float var_r = mean_sq_r - (mean_r * mean_r);
      float rms_v_r = (var_r > 0.0f) ? sqrt(var_r) : 0.0f;

      float mean_y = sum_y / sample_count;
      float mean_sq_y = sum_sq_y / sample_count;
      float var_y = mean_sq_y - (mean_y * mean_y);
      float rms_v_y = (var_y > 0.0f) ? sqrt(var_y) : 0.0f;

      float mean_b = sum_b / sample_count;
      float mean_sq_b = sum_sq_b / sample_count;
      float var_b = mean_sq_b - (mean_b * mean_b);
      float rms_v_b = (var_b > 0.0f) ? sqrt(var_b) : 0.0f;

      float c_r = rms_v_r / ACS712_SENS_30A;
      float c_y = rms_v_y / ACS712_SENS_30A;
      float c_b = rms_v_b / ACS712_SENS_20A;

      // Apply a noise gate of 0.15A to ignore tiny residual ambient noise
      current_data.current_r = (c_r < 0.15f) ? 0.0f : c_r;
      current_data.current_y = (c_y < 0.15f) ? 0.0f : c_y;
      current_data.current_b = (c_b < 0.15f) ? 0.0f : c_b;
    }

    last_current_poll = now;
  }

  // 4. Read MPU6050 Accel/Gyro
  mpu6050_read(current_data.accel_x, current_data.accel_y, current_data.accel_z,
               current_data.gyro_x, current_data.gyro_y, current_data.gyro_z);

  // 5. Update local relay state feedback
  current_data.relay_r = relay_get_state(PHASE_R);
  current_data.relay_y = relay_get_state(PHASE_Y);
  current_data.relay_b = relay_get_state(PHASE_B);

  // 6. Set timestamp in seconds since boot
  current_data.timestamp = millis() / 1000;
}


void sensor_manager_get_data(SensorData &data) {
  data = current_data;
}
