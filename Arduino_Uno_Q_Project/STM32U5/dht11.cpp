#include "dht11.h"
#include "configuration.h"
#include "DHT.h"

#define DHT_TYPE DHT11
static DHT dht_sensor(PIN_DHT11, DHT_TYPE);

void dht11_init(void) {
  dht_sensor.begin();
}

bool dht11_read(float &temp, float &humidity) {
  float t = dht_sensor.readTemperature();
  float h = dht_sensor.readHumidity();
  
  if (isnan(t) || isnan(h)) {
    temp = DHT11_ERROR_VAL;
    humidity = DHT11_ERROR_VAL;
    return false; // Fail
  }
  
  temp = t;
  humidity = h;
  return true;
}
