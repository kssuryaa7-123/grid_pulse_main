#ifndef __DHT11_H__
#define __DHT11_H__

#include <Arduino.h>

// Sentinel error value for failed reads
#define DHT11_ERROR_VAL -999.0f

// Initialize DHT11 sensor
void dht11_init(void);

// Read ambient temperature (Celsius) and humidity (RH %). Returns true if successful.
bool dht11_read(float &temp, float &humidity);

#endif /* __DHT11_H__ */
