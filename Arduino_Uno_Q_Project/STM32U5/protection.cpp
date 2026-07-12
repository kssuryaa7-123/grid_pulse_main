#include "protection.h"
#include "relay.h"
#include "configuration.h"
#include "ds18b20.h"

static float temp_limit = DEFAULT_TEMP_THRESHOLD;
static float current_limit = DEFAULT_CURRENT_THRESHOLD;
static float imbalance_limit = DEFAULT_IMBALANCE_THRESHOLD;
static bool protection_active = true;
static HealthState current_health_state = HEALTH_NORMAL;

void protection_init(void) {
  temp_limit = DEFAULT_TEMP_THRESHOLD;
  current_limit = DEFAULT_CURRENT_THRESHOLD;
  imbalance_limit = DEFAULT_IMBALANCE_THRESHOLD;
  protection_active = true;
  current_health_state = HEALTH_NORMAL;
}

void protection_evaluate(const SensorData &data) {
  // 1. Check AI-driven health state trip recommendation
  if (current_health_state == HEALTH_RECOMMENDED_TRIP) {
    // Validate sensor data validity before executing recommended trip
    bool data_valid = (data.transformer_temp != DS18B20_ERROR_VAL) && 
                      (data.current_r < 50.0f) && 
                      (data.current_y < 50.0f) && 
                      (data.current_b < 50.0f);
    
    if (data_valid) {
      // Execute the requested system-wide trip
      trip_phase_r();
      trip_phase_y();
      trip_phase_b();
    }
  }

  // If local deterministic protection is disabled (bypassed), do not evaluate safety thresholds
  if (!protection_active) {
    return;
  }

  // 2. Overtemperature Trip (Trips all phases for thermal protection)
  if (data.transformer_temp > temp_limit && data.transformer_temp != DS18B20_ERROR_VAL) {
    trip_phase_r();
    trip_phase_y();
    trip_phase_b();
  }

  // 3. Overcurrent Trip (Trips only the affected phase)
  if (data.current_r > current_limit) {
    trip_phase_r();
  }
  if (data.current_y > current_limit) {
    trip_phase_y();
  }
  if (data.current_b > current_limit) {
    trip_phase_b();
  }

  // 4. Phase Imbalance Trip (Trips all phases if deviation exceeds limits)
  float currents[3] = {data.current_r, data.current_y, data.current_b};
  float max_c = currents[0];
  float min_c = currents[0];
  for (int i = 1; i < 3; i++) {
    if (currents[i] > max_c) max_c = currents[i];
    if (currents[i] < min_c) min_c = currents[i];
  }
  
  if ((max_c - min_c) > imbalance_limit) {
    trip_phase_r();
    trip_phase_y();
    trip_phase_b();
  }

  // 5. Shaking / Vibration Trip (Continuous shaking for 3 seconds)
  // Only evaluate vibration if the MPU-6050 is connected and reporting non-zero accelerometer values
  bool is_mpu_connected = (data.accel_x != 0.0f || data.accel_y != 0.0f || data.accel_z != 0.0f);
  
  bool is_shaking = false;
  if (is_mpu_connected) {
    float a_total = sqrt(data.accel_x * data.accel_x + data.accel_y * data.accel_y + data.accel_z * data.accel_z);
    float a_dev = abs(a_total - 1.0f); // Gravity is 1.0g at rest
    
    is_shaking = (a_dev > ACCEL_SHAKE_DEV_G) || 
                 (abs(data.gyro_x) > GYRO_SHAKE_DPS) || 
                 (abs(data.gyro_y) > GYRO_SHAKE_DPS) || 
                 (abs(data.gyro_z) > GYRO_SHAKE_DPS);
  }
                    
  static uint32_t last_shake_time = 0;
  static uint32_t shake_start_time = 0;

  if (is_shaking) {
    last_shake_time = millis();
  }

  // Keep the shaking state active if a shake occurred within the last 500ms (zero-crossing window)
  bool active_shaking = (last_shake_time != 0) && (millis() - last_shake_time < 500);

  if (active_shaking) {
    if (shake_start_time == 0) {
      shake_start_time = millis(); // Start timer
    } else if (millis() - shake_start_time >= SHAKE_DURATION_MS) {
      trip_phase_r();
      trip_phase_y();
      trip_phase_b();
    }
  } else {
    shake_start_time = 0; // Reset timer if shaking stops completely for >500ms
  }
}

float protection_get_temp_limit(void) { return temp_limit; }
void protection_set_temp_limit(float limit) { temp_limit = limit; }

float protection_get_current_limit(void) { return current_limit; }
void protection_set_current_limit(float limit) { current_limit = limit; }

float protection_get_imbalance_limit(void) { return imbalance_limit; }
void protection_set_imbalance_limit(float limit) { imbalance_limit = limit; }

HealthState protection_get_health_state(void) { return current_health_state; }
void protection_set_health_state(HealthState state) { current_health_state = state; }

void protection_enable(bool enable) { protection_active = enable; }
bool protection_is_enabled(void) { return protection_active; }

int protection_get_system_health(void) {
  // If any relay is tripped, return 1 (FAULT/TRIPPED), else return 0 (HEALTHY)
  if (!relay_get_state(PHASE_R) || !relay_get_state(PHASE_Y) || !relay_get_state(PHASE_B)) {
    return 1;
  }
  return 0;
}
