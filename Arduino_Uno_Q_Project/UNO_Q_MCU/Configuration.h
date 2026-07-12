#ifndef __CONFIGURATION_H__
#define __CONFIGURATION_H__

// Default Safety Thresholds
#define DEFAULT_TEMP_THRESHOLD        75.0f // DS18B20 Overtemperature Limit in °C
#define DEFAULT_CURRENT_THRESHOLD      3.0f // ACS712 Overcurrent Limit in Amperes
#define DEFAULT_IMBALANCE_THRESHOLD    1.0f // Phase Current Imbalance Limit in Amperes

// Configuration Threshold Indexes (for RPC modification)
#define THRESHOLD_TEMP                 0
#define THRESHOLD_CURRENT              1
#define THRESHOLD_IMBALANCE            2

#endif /* __CONFIGURATION_H__ */
