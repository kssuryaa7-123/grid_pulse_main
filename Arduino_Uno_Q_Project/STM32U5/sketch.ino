#include "sensor_manager.h"
#include "relay.h"
#include "protection.h"
#include "rpc_server.h"
#include "logger.h"

// Task scheduling variables
static uint32_t last_sensor_update = 0;
static uint32_t last_protection_check = 0;
static uint32_t last_log_time = 0;

void setup() {
  // Initialize modular components
  logger_init();
  relay_init();
  sensor_manager_init();
  protection_init();
  rpc_server_init();
}

void loop() {
  uint32_t current_time = millis();

  // Task 1: Update Sensor Measurements (Every 10 ms)
  if (current_time - last_sensor_update >= 10 || last_sensor_update == 0) {
    sensor_manager_update();
    last_sensor_update = current_time;
  }

  // Task 2: Evaluate Protection Thresholds (Every 50 ms)
  if (current_time - last_protection_check >= 50 || last_protection_check == 0) {
    SensorData data;
    sensor_manager_get_data(data);
    protection_evaluate(data);
    last_protection_check = current_time;
  }

  // Task 3: Serial Console Diagnostics (Every 1000 ms)
  if (current_time - last_log_time >= 1000 || last_log_time == 0) {
    SensorData data;
    sensor_manager_get_data(data);
    logger_print_data(data);
    last_log_time = current_time;
  }
}
