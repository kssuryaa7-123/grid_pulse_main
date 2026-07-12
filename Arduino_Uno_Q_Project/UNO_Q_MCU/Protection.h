#ifndef __PROTECTION_H__
#define __PROTECTION_H__

#include "SensorManager.h"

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

// Protection bypass control (useful for testing on lab bench)
void protection_enable(bool enable);
bool protection_is_enabled(void);

#endif /* __PROTECTION_H__ */

