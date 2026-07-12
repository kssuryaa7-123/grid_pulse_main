#include "acs712.h"
#include "configuration.h"

// Moving average filters
static float filter_buf_r[FILTER_SAMPLES];
static float filter_buf_y[FILTER_SAMPLES];
static float filter_buf_b[FILTER_SAMPLES];
static int filter_idx = 0;

// Simulation variables
static bool sim_mode_active = false;
static float sim_current_r = 1.0f;
static float sim_current_y = 1.0f;
static float sim_current_b = 1.0f;

// Fallback values
static float last_measured_r = 0.0f;
static float last_measured_y = 0.0f;
static float last_measured_b = 0.0f;

void acs712_init(void) {
  analogReadResolution(12);
  
  // Clear filter buffers
  for (int i = 0; i < FILTER_SAMPLES; i++) {
    filter_buf_r[i] = 0.0f;
    filter_buf_y[i] = 0.0f;
    filter_buf_b[i] = 0.0f;
  }
  filter_idx = 0;
}

// Add value to moving average buffer and return the average
static float apply_filter(float val, float *buf) {
  buf[filter_idx] = val;
  float sum = 0.0f;
  for (int i = 0; i < FILTER_SAMPLES; i++) {
    sum += buf[i];
  }
  return sum / FILTER_SAMPLES;
}

void acs712_read_currents(float &c_r, float &c_y, float &c_b) {
  uint32_t start_rms = micros();
  float sum_r = 0.0f, sum_sq_r = 0.0f;
  float sum_y = 0.0f, sum_sq_y = 0.0f;
  float sum_b = 0.0f, sum_sq_b = 0.0f;
  uint32_t sample_count = 0;

  // Sample continuously over a 20ms window (one full 50Hz cycle)
  while (micros() - start_rms < 20000) {
    float v_r = ((float)analogRead(PIN_ACS_R) / ADC_RESOLUTION) * ADC_VREF * VOLTAGE_DIVIDER_SCALE;
    float v_y = ((float)analogRead(PIN_ACS_Y) / ADC_RESOLUTION) * ADC_VREF * VOLTAGE_DIVIDER_SCALE;
    float v_b = ((float)analogRead(PIN_ACS_B) / ADC_RESOLUTION) * ADC_VREF * VOLTAGE_DIVIDER_SCALE;

    sum_r += v_r;
    sum_sq_r += v_r * v_r;

    sum_y += v_y;
    sum_sq_y += v_y * v_y;

    sum_b += v_b;
    sum_sq_b += v_b * v_b;

    sample_count++;
    delayMicroseconds(200); // ~5kHz sampling rate
  }

  float raw_c_r = 0.0f;
  float raw_c_y = 0.0f;
  float raw_c_b = 0.0f;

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

    raw_c_r = rms_v_r / ACS712_SENS_30A;
    raw_c_y = rms_v_y / ACS712_SENS_30A;
    raw_c_b = rms_v_b / ACS712_SENS_20A;
    
    // Apply a noise gate of 0.15A to ignore tiny residual ambient noise
    if (raw_c_r < 0.15f) raw_c_r = 0.0f;
    if (raw_c_y < 0.15f) raw_c_y = 0.0f;
    if (raw_c_b < 0.15f) raw_c_b = 0.0f;
  }

  // Apply Moving Average Filtering
  c_r = apply_filter(raw_c_r, filter_buf_r);
  c_y = apply_filter(raw_c_y, filter_buf_y);
  c_b = apply_filter(raw_c_b, filter_buf_b);

  // Store latest measured currents for fallback
  last_measured_r = c_r;
  last_measured_y = c_y;
  last_measured_b = c_b;

  // Increment filter index
  filter_idx = (filter_idx + 1) % FILTER_SAMPLES;
}

void CurrentSensor_SetSimMode(bool active) {
  sim_mode_active = active;
}

bool CurrentSensor_GetSimMode(void) {
  return sim_mode_active;
}

void CurrentSensor_SetSimCurrent(int phase, float current) {
  if (phase == 0) sim_current_r = current;
  else if (phase == 1) sim_current_y = current;
  else if (phase == 2) sim_current_b = current;
}

float CurrentSensor_GetPhaseCurrent(int phase) {
  if (sim_mode_active) {
    if (phase == 0) return sim_current_r;
    if (phase == 1) return sim_current_y;
    if (phase == 2) return sim_current_b;
  }
  
  // Normal mode: fallback to physical measurement
  if (phase == 0) return last_measured_r;
  if (phase == 1) return last_measured_y;
  if (phase == 2) return last_measured_b;
  return 0.0f;
}
