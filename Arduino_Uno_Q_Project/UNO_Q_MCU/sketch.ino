#include "SensorManager.h"
#include "RelayController.h"
#include "Protection.h"
#include "RPCServer.h"
#include "Logger.h"

// Task scheduling time trackers
static uint32_t last_sensor_update = 0;
static uint32_t last_protection_check = 0;
static uint32_t last_log_time = 0;

void setup() {
  // 1. Initialize serial debug logging
  logger_init();

  // 2. Initialize hardware modules
  relay_init();
  sensor_manager_init();
  protection_init();

  // 3. Initialize RPC Server (exposes methods to Qualcomm)
  rpc_server_init();

  Serial.println("[SYSTEM] Arduino UNO Q MCU Firmware Initialized Successfully.");
}

void loop() {
  uint32_t current_time = millis();

  // Task 1: Update Sensor Measurements (Every 10 ms)
  if (current_time - last_sensor_update >= 10) {
    sensor_manager_update();
    last_sensor_update = current_time;
  }

  // Task 2: Evaluate Protection Logic (Every 50 ms)
  if (current_time - last_protection_check >= 50) {
    SensorData data;
    sensor_manager_get_data(data);
    protection_evaluate(data);
    last_protection_check = current_time;
  }

  // Task 3: Output Telemetry Debug Logs (Every 1000 ms)
  if (current_time - last_log_time >= 1000) {
    SensorData data;
    sensor_manager_get_data(data);
    logger_print_data(data);
    last_log_time = current_time;
  }
}
