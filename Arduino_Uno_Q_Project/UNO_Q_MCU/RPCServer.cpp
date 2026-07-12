#include "RPCServer.h"
#include "SensorManager.h"
#include "RelayController.h"
#include "Protection.h"
#include "Configuration.h"
#include <Arduino_RouterBridge.h>

// RPC handler functions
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
  if (phase >= 0 && phase < 3) {
    relay_off(phase);
    return true;
  }
  return false;
}

static bool rpc_reset_trip(int phase) {
  if (phase >= 0 && phase < 3) {
    relay_on(phase);
    return true;
  } else if (phase == -1) {
    reset_trip();
    return true;
  }
  return false;
}

static bool rpc_update_threshold(int type, float value) {
  if (type == THRESHOLD_TEMP) {
    protection_set_temp_limit(value);
    return true;
  } else if (type == THRESHOLD_CURRENT) {
    protection_set_current_limit(value);
    return true;
  } else if (type == THRESHOLD_IMBALANCE) {
    protection_set_imbalance_limit(value);
    return true;
  }
  return false;
}

static int rpc_get_system_health(void) {
  // If any relay is OFF/tripped, system health is 1 (fault), otherwise 0 (healthy)
  if (!relay_get_state(PHASE_R) || !relay_get_state(PHASE_Y) || !relay_get_state(PHASE_B)) {
    return 1;
  }
  return 0;
}

static bool rpc_enable_protection(bool enable) {
  protection_enable(enable);
  return true;
}

static bool rpc_is_protection_enabled(void) {
  return protection_is_enabled();
}

void rpc_server_init(void) {
  // 1. Initialize official Router Bridge
  Bridge.begin();

  // 2. Register RPC callbacks to be served by the MPU
  Bridge.provide("GetSensorData", rpc_get_sensor_data);
  Bridge.provide("GetRelayStatus", rpc_get_relay_status);
  Bridge.provide("TripPhase", rpc_trip_phase);
  Bridge.provide("ResetTrip", rpc_reset_trip);
  Bridge.provide("UpdateThreshold", rpc_update_threshold);
  Bridge.provide("GetSystemHealth", rpc_get_system_health);
  Bridge.provide("EnableProtection", rpc_enable_protection);
  Bridge.provide("IsProtectionEnabled", rpc_is_protection_enabled);
}

