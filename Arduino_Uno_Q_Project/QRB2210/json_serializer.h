#ifndef __JSON_SERIALIZER_H__
#define __JSON_SERIALIZER_H__

#include "rpc_client.h"
#include <string>

// Serialize telemetry measurements into JSON
std::string Serialize_SensorData(const std::string &device_id, const MPU_SensorData &data, int health_state);

// Serialize system online/offline state into JSON
std::string Serialize_SystemStatus(const std::string &device_id, bool online);

// Serialize safety events/alerts into JSON
std::string Serialize_Event(const std::string &device_id, const std::string &event_type, const std::string &details);

#endif /* __JSON_SERIALIZER_H__ */
