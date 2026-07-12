#include "Protection.h"
#include "RelayController.h"
#include "Configuration.h"

// Protection Threshold Variables
static float temp_limit = DEFAULT_TEMP_THRESHOLD;
static float current_limit = DEFAULT_CURRENT_THRESHOLD;
static float imbalance_limit = DEFAULT_IMBALANCE_THRESHOLD;
static bool protection_active = true;

void protection_init(void) {
  // Can be used to load thresholds from non-volatile storage later
  temp_limit = DEFAULT_TEMP_THRESHOLD;
  current_limit = DEFAULT_CURRENT_THRESHOLD;
  imbalance_limit = DEFAULT_IMBALANCE_THRESHOLD;
  protection_active = true;
}

void protection_evaluate(const SensorData &data) {
  // If protection is disabled (bypassed), do not evaluate or trigger trips
  if (!protection_active) {
    return;
  }

  // 1. Overtemperature Trip (Trips all phases for thermal protection)
  if (data.transformer_temp > temp_limit) {
    trip_phase_r();
    trip_phase_y();
    trip_phase_b();
  }

  // 2. Overcurrent Trip (Trips only the affected phase)
  if (data.current_r > current_limit) {
    trip_phase_r();
  }
  if (data.current_y > current_limit) {
    trip_phase_y();
  }
  if (data.current_b > current_limit) {
    trip_phase_b();
  }

  // 3. Phase Imbalance Trip (Trips all phases if deviation exceeds limits)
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

  // 4. Shaking / Vibration Trip (Continuous shaking for 3 seconds)
  float a_total = sqrt(data.accel_x * data.accel_x + data.accel_y * data.accel_y + data.accel_z * data.accel_z);
  float a_dev = abs(a_total - 1.0f); // Gravity is 1.0g at rest
  
  // Shake detected if acceleration deviates by >0.4g or angular velocity > 60 deg/s
  bool is_shaking = (a_dev > 0.4f) || (abs(data.gyro_x) > 60.0f) || (abs(data.gyro_y) > 60.0f) || (abs(data.gyro_z) > 60.0f);
  static uint32_t shake_start_time = 0;

  if (is_shaking) {
    if (shake_start_time == 0) {
      shake_start_time = millis(); // Start timer
    } else if (millis() - shake_start_time >= 3000) {
      // Tripped continuously for 3 seconds
      trip_phase_r();
      trip_phase_y();
      trip_phase_b();
    }
  } else {
    shake_start_time = 0; // Reset timer if shaking stops
  }
}

float protection_get_temp_limit(void) { return temp_limit; }
void protection_set_temp_limit(float limit) { temp_limit = limit; }

float protection_get_current_limit(void) { return current_limit; }
void protection_set_current_limit(float limit) { current_limit = limit; }

float protection_get_imbalance_limit(void) { return imbalance_limit; }
void protection_set_imbalance_limit(float limit) { imbalance_limit = limit; }

void protection_enable(bool enable) { protection_active = enable; }
bool protection_is_enabled(void) { return protection_active; }

