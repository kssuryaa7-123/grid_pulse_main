#ifndef __LOGGER_H__
#define __LOGGER_H__

#include "rpc_client.h"
#include <string>

// Print periodic status reports containing MQTT connectivity, RPC status, and sensor readings
void Logger_PrintReport(const MPU_SensorData &data, int health_state, bool mqtt_connected, bool rpc_connected);

#endif /* __LOGGER_H__ */
