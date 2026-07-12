#include "voltage_sensor.h"
#include "configuration.h"
#include "relay.h"

// Simulation variables - declared at top so all functions can access them
static bool sim_mode_active = false;
static float sim_voltage_r = 12.0f;
static float sim_voltage_y = 12.0f;
static float sim_voltage_b = 12.0f;

// Last measured hardware values (fallback when sim is off)
static float last_measured_r = 0.0f;
static float last_measured_y = 0.0f;
static float last_measured_b = 0.0f;

void voltage_sensor_init(void) {
  // No hardware init needed for now — placeholder for future ADC voltage divider pins
  sim_mode_active = false;
  sim_voltage_r = 12.0f;
  sim_voltage_y = 12.0f;
  sim_voltage_b = 12.0f;
}

void voltage_sensor_read(float &v_r, float &v_y, float &v_b) {
  // Hardware voltage divider ADC reading placeholder
  // When real voltage sensors are wired, replace 0.0f with analogRead() + scaling
  v_r = 0.0f;
  v_y = 0.0f;
  v_b = 0.0f;

  // Store last hardware measurements for fallback
  last_measured_r = v_r;
  last_measured_y = v_y;
  last_measured_b = v_b;
}

void VoltageSensor_SetSimMode(bool active) {
  sim_mode_active = active;
}

bool VoltageSensor_GetSimMode(void) {
  return sim_mode_active;
}

void VoltageSensor_SetSimVoltage(int phase, float voltage) {
  if (phase == PHASE_R) sim_voltage_r = voltage;
  else if (phase == PHASE_Y) sim_voltage_y = voltage;
  else if (phase == PHASE_B) sim_voltage_b = voltage;
}

float VoltageSensor_GetPhaseVoltage(int phase) {
  if (sim_mode_active) {
    if (phase == PHASE_R) return sim_voltage_r;
    if (phase == PHASE_Y) return sim_voltage_y;
    if (phase == PHASE_B) return sim_voltage_b;
  }

  // Normal mode: return last hardware measurement
  if (phase == PHASE_R) return last_measured_r;
  if (phase == PHASE_Y) return last_measured_y;
  if (phase == PHASE_B) return last_measured_b;
  return 0.0f;
}
