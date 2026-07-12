#include "ds18b20.h"
#include "configuration.h"
#include "OneWire.h"
#include "DallasTemperature.h"

static OneWire one_wire(PIN_DS18B20);
static DallasTemperature ds18b20_sensor(&one_wire);

void ds18b20_init(void) {
  ds18b20_sensor.begin();
  ds18b20_sensor.setWaitForConversion(false); // Make conversion non-blocking
  ds18b20_sensor.requestTemperatures();       // Trigger initial request
}

void ds18b20_request_temp(void) {
  ds18b20_sensor.requestTemperatures();
}

float ds18b20_read_temp(void) {
  float temp = ds18b20_sensor.getTempCByIndex(0);
  if (temp == DEVICE_DISCONNECTED_C || temp < -50.0f) {
    return DS18B20_ERROR_VAL; // Failed reading / disconnected
  }
  return temp;
}
