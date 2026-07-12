#ifndef __CONFIGURATION_H__
#define __CONFIGURATION_H__

// Pin Mappings
#define PIN_DS18B20            2   // Arduino Pin D2
#define PIN_DHT11              3   // Arduino Pin D3

#define PIN_ACS_R              A0  // Analog Pin A0
#define PIN_ACS_Y              A1  // Analog Pin A1
#define PIN_ACS_B              A2  // Analog Pin A2

#define PIN_RELAY_R            8   // Digital Pin D8
#define PIN_RELAY_Y            9   // Digital Pin D9
#define PIN_RELAY_B            10  // Digital Pin D10

// ACS712 Configuration Constants
#define ADC_VREF               3.3f
#define ADC_RESOLUTION         4095.0f
#define VOLTAGE_DIVIDER_SCALE  1.56f   // 5.6k top, 10k bottom -> (5.6+10)/10 = 1.56
#define ACS712_SENS_30A        0.066f  // 30A model sensitivity in V/A (Phases R & Y)
#define ACS712_SENS_20A        0.100f  // 20A model sensitivity in V/A (Phase B)

// Moving Average Filter Size
#define FILTER_SAMPLES         10

// Default Safety Thresholds
#define DEFAULT_TEMP_THRESHOLD        75.0f // DS18B20 Overtemperature Limit in °C
#define DEFAULT_CURRENT_THRESHOLD      3.0f // ACS712 Overcurrent Limit in Amperes
#define DEFAULT_IMBALANCE_THRESHOLD    1.0f // Phase Current Imbalance Limit in Amperes

// Vibration Shaking Thresholds
#define ACCEL_SHAKE_DEV_G             0.4f  // Deviation from gravity (1.0g) to define a shake
#define GYRO_SHAKE_DPS                60.0f // Gyro angular rate (deg/s) to define a shake
#define SHAKE_DURATION_MS             3000  // Shaking must be sustained for 3 seconds to trip

// Configuration Indexes (for RPC threshold configuration)
#define THRESHOLD_TEMP                 0
#define THRESHOLD_CURRENT              1
#define THRESHOLD_IMBALANCE            2

#endif /* __CONFIGURATION_H__ */
