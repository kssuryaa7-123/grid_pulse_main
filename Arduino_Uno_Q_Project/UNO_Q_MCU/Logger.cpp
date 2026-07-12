#include "Logger.h"
#include "RelayController.h"

void logger_init(void) {
  Serial.begin(115200);
}

void logger_print_data(const SensorData &data) {
  // Format and print all sensor values to Serial
  Serial.println("=================================================");
  Serial.print("Timestamp: "); Serial.print(data.timestamp); Serial.println(" s");
  
  Serial.print("Transformer Temp: "); Serial.print(data.transformer_temp, 2); Serial.println(" C");
  Serial.print("Ambient Temp:     "); Serial.print(data.ambient_temp, 2);     Serial.println(" C");
  Serial.print("Humidity:         "); Serial.print(data.humidity, 2);         Serial.println(" %");
  
  Serial.print("Phase Currents:   R="); Serial.print(data.current_r, 3);
  Serial.print(" A, Y="); Serial.print(data.current_y, 3);
  Serial.print(" A, B="); Serial.print(data.current_b, 3); Serial.println(" A");
  
  Serial.print("MPU6050 Accel:    X="); Serial.print(data.accel_x, 4);
  Serial.print(", Y="); Serial.print(data.accel_y, 4);
  Serial.print(", Z="); Serial.println(data.accel_z, 4);
  
  Serial.print("MPU6050 Gyro:     X="); Serial.print(data.gyro_x, 4);
  Serial.print(", Y="); Serial.print(data.gyro_y, 4);
  Serial.print(", Z="); Serial.println(data.gyro_z, 4);
  
  Serial.print("Relays:           R="); Serial.print(data.relay_r ? "ON" : "TRIPPED");
  Serial.print(", Y="); Serial.print(data.relay_y ? "ON" : "TRIPPED");
  Serial.print(", B="); Serial.println(data.relay_b ? "ON" : "TRIPPED");
  Serial.println("=================================================");
}
