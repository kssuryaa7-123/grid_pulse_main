#include "logger.h"
#include "relay.h"
#include "protection.h"
#include "ds18b20.h"

void logger_init(void) {
  Serial.begin(115200);
}

void logger_print_data(const SensorData &data) {
  Serial.println("=================================================");
  Serial.print("Timestamp: "); Serial.print(data.timestamp); Serial.println(" s");
  
  if (data.transformer_temp == DS18B20_ERROR_VAL) {
    Serial.println("Transformer Temp: ERROR / DISCONNECTED");
  } else {
    Serial.print("Transformer Temp: "); Serial.print(data.transformer_temp, 2); Serial.println(" C");
  }
  
  Serial.print("Ambient Temp:     "); Serial.print(data.ambient_temp, 2);     Serial.println(" C");
  Serial.print("Humidity:         "); Serial.print(data.humidity, 2);         Serial.println(" %");
  
  Serial.print("Phase Currents:   R="); Serial.print(data.current_r, 3);
  Serial.print(" A, Y="); Serial.print(data.current_y, 3);
  Serial.print(" A, B="); Serial.print(data.current_b, 3); Serial.println(" A");

  Serial.print("Phase Voltages:   R="); Serial.print(data.voltage_r, 2);
  Serial.print(" V, Y="); Serial.print(data.voltage_y, 2);
  Serial.print(" V, B="); Serial.print(data.voltage_b, 2); Serial.println(" V");
  
  Serial.print("MPU6050 Accel:    X="); Serial.print(data.accel_x, 4);
  Serial.print(", Y="); Serial.print(data.accel_y, 4);
  Serial.print(", Z="); Serial.println(data.accel_z, 4);
  
  Serial.print("MPU6050 Gyro:     X="); Serial.print(data.gyro_x, 4);
  Serial.print(", Y="); Serial.print(data.gyro_y, 4);
  Serial.print(", Z="); Serial.println(data.gyro_z, 4);
  
  Serial.print("Relays:           R="); Serial.print(data.relay_r ? "ON" : "TRIPPED");
  Serial.print(", Y="); Serial.print(data.relay_y ? "ON" : "TRIPPED");
  Serial.print(", B="); Serial.println(data.relay_b ? "ON" : "TRIPPED");
  
  // Health states
  HealthState state = protection_get_health_state();
  Serial.print("AI Health State:  ");
  if (state == HEALTH_NORMAL) Serial.println("NORMAL");
  else if (state == HEALTH_KEEP_MONITORING) Serial.println("KEEP MONITORING");
  else if (state == HEALTH_SUSPECTED_ANOMALY) Serial.println("SUSPECTED ANOMALY");
  else if (state == HEALTH_RECOMMENDED_TRIP) Serial.println("RECOMMENDED TRIP (FAULT)");
  
  Serial.print("System Health:    ");
  Serial.println(protection_get_system_health() == 0 ? "HEALTHY" : "TRIPPED/FAULT");
  Serial.println("=================================================");
}
