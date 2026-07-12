#ifndef __DS18B20_H__
#define __DS18B20_H__

#include <Arduino.h>

// Sentinel value returned on DS18B20 hardware disconnect or error
#define DS18B20_ERROR_VAL -999.0f

// Initialize OneWire bus and configure DallasTemperature in non-blocking mode
void ds18b20_init(void);

// Fetch the temperature from the last conversion (returns value in Celsius)
float ds18b20_read_temp(void);

// Request a new temperature conversion (returns instantly; takes ~750ms to convert)
void ds18b20_request_temp(void);

#endif /* __DS18B20_H__ */
