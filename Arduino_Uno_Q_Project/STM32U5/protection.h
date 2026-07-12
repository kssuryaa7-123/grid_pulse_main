#ifndef __PROTECTION_H__
#define __PROTECTION_H__

#include "sensor_manager.h"

// AI Placeholder health state enum
typedef enum
{
  HEALTH_NORMAL = 0,
  HEALTH_KEEP_MONITORING = 1,
  HEALTH_SUSPECTED_ANOMALY = 2,
  HEALTH_RECOMMENDED_TRIP = 3
} HealthState;

// Initialize Protection Layer
void protection_init(void);

// Evaluates thresholds and executes trips if necessary
void protection_evaluate(const SensorData &data);

// Dynamic Threshold Getters/Setters
float protection_get_temp_limit(void);
void protection_set_temp_limit(float limit);

float protection_get_current_limit(void);
void protection_set_current_limit(float limit);

float protection_get_imbalance_limit(void);
void protection_set_imbalance_limit(float limit);

// AI Health state placeholder functions
HealthState protection_get_health_state(void);
void protection_set_health_state(HealthState state);

// Protection bypass control (useful for testing on lab bench)
void protection_enable(bool enable);
bool protection_is_enabled(void);

// Get aggregate system health (0=HEALTHY, 1=FAULT/TRIPPED)
int protection_get_system_health(void);

#endif /* __PROTECTION_H__ */
