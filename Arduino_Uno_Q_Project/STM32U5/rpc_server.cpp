#include "rpc_server.h"
#include "sensor_manager.h"
#include "relay.h"
#include "protection.h"
#include "configuration.h"
#include "acs712.h"
#include "voltage_sensor.h"
#include <Arduino_RouterBridge.h>

// RPC Methods handlers
static String rpc_get_sensor_data(void) {
  SensorData data;
  sensor_manager_get_data(data);

  // Serialize the structure into a comma-separated String
  String out = "";
  out += String(data.transformer_temp, 2) + ",";
  out += String(data.ambient_temp, 2) + ",";
  out += String(data.humidity, 2) + ",";
  out += String(data.current_r, 3) + ",";
  out += String(data.current_y, 3) + ",";
  out += String(data.current_b, 3) + ",";
  out += String(data.voltage_r, 2) + ",";
  out += String(data.voltage_y, 2) + ",";
  out += String(data.voltage_b, 2) + ",";
  out += String(data.accel_x, 4) + ",";
  out += String(data.accel_y, 4) + ",";
  out += String(data.accel_z, 4) + ",";
  out += String(data.gyro_x, 4) + ",";
  out += String(data.gyro_y, 4) + ",";
  out += String(data.gyro_z, 4) + ",";
  out += String(data.relay_r ? 1 : 0) + ",";
  out += String(data.relay_y ? 1 : 0) + ",";
  out += String(data.relay_b ? 1 : 0) + ",";
  out += String(data.timestamp);
  return out;
}

static String rpc_get_relay_status(void) {
  String out = "";
  out += String(relay_get_state(PHASE_R) ? 1 : 0) + ",";
  out += String(relay_get_state(PHASE_Y) ? 1 : 0) + ",";
  out += String(relay_get_state(PHASE_B) ? 1 : 0);
  return out;
}

static bool rpc_trip_phase(int phase) {
  if (phase == 0) trip_phase_r();
  else if (phase == 1) trip_phase_y();
  else if (phase == 2) trip_phase_b();
  else return false;
  return true;
}

static bool rpc_reset_trip(int phase) {
  reset_trip(phase);
  return true;
}

static String rpc_get_health_state(void) {
  return String((int)protection_get_health_state());
}

static bool rpc_set_health_state(int state) {
  if (state >= 0 && state <= 3) {
    protection_set_health_state((HealthState)state);
    return true;
  }
  return false;
}

static String rpc_get_system_health(void) {
  return String(protection_get_system_health());
}

static bool rpc_enable_protection(bool enable) {
  protection_enable(enable);
  return true;
}

static bool rpc_is_protection_enabled(void) {
  return protection_is_enabled();
}

static bool rpc_set_sim_currents(String r_str, String y_str, String b_str) {
  float r = r_str.toFloat();
  float y = y_str.toFloat();
  float b = b_str.toFloat();
  CurrentSensor_SetSimMode(true);
  CurrentSensor_SetSimCurrent(PHASE_R, r);
  CurrentSensor_SetSimCurrent(PHASE_Y, y);
  CurrentSensor_SetSimCurrent(PHASE_B, b);
  return true;
}

static bool rpc_reset_sim_currents(void) {
  CurrentSensor_SetSimMode(false);
  CurrentSensor_SetSimCurrent(PHASE_R, 1.0f);
  CurrentSensor_SetSimCurrent(PHASE_Y, 1.0f);
  CurrentSensor_SetSimCurrent(PHASE_B, 1.0f);
  return true;
}

static bool rpc_set_sim_voltages(String r_str, String y_str, String b_str) {
  float r = r_str.toFloat();
  float y = y_str.toFloat();
  float b = b_str.toFloat();
  VoltageSensor_SetSimMode(true);
  VoltageSensor_SetSimVoltage(PHASE_R, r);
  VoltageSensor_SetSimVoltage(PHASE_Y, y);
  VoltageSensor_SetSimVoltage(PHASE_B, b);
  return true;
}

static bool rpc_reset_sim_voltages(void) {
  VoltageSensor_SetSimMode(false);
  VoltageSensor_SetSimVoltage(PHASE_R, 12.0f);
  VoltageSensor_SetSimVoltage(PHASE_Y, 12.0f);
  VoltageSensor_SetSimVoltage(PHASE_B, 12.0f);
  return true;
}

static bool rpc_set_threshold(int type, float limit) {
  if (type == THRESHOLD_TEMP) {
    protection_set_temp_limit(limit);
  } else if (type == THRESHOLD_CURRENT) {
    protection_set_current_limit(limit);
  } else if (type == THRESHOLD_IMBALANCE) {
    protection_set_imbalance_limit(limit);
  } else {
    return false;
  }
  return true;
}

void rpc_server_init(void) {
  // Begin the global official Bridge instance
  Bridge.begin();

  // Register all high-level RPC functions
  Bridge.provide("GetSensorData", rpc_get_sensor_data);
  Bridge.provide("GetRelayStatus", rpc_get_relay_status);
  Bridge.provide("TripPhase", rpc_trip_phase);
  Bridge.provide("ResetTrip", rpc_reset_trip);
  Bridge.provide("GetHealthState", rpc_get_health_state);
  Bridge.provide("SetHealthState", rpc_set_health_state);
  Bridge.provide("GetSystemHealth", rpc_get_system_health);
  
  // Also register bypass/configurations for system operations
  Bridge.provide("EnableProtection", rpc_enable_protection);
  Bridge.provide("IsProtectionEnabled", rpc_is_protection_enabled);
  Bridge.provide("SetThreshold", rpc_set_threshold);
  
  // Simulation methods
  Bridge.provide("SetSimCurrents", rpc_set_sim_currents);
  Bridge.provide("ResetSimCurrents", rpc_reset_sim_currents);
  Bridge.provide("SetSimVoltages", rpc_set_sim_voltages);
  Bridge.provide("ResetSimVoltages", rpc_reset_sim_voltages);
}
