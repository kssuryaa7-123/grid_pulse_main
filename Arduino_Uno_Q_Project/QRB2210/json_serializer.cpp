#include "json_serializer.h"
#include <cjson/cJSON.h>
#include <time.h>
#include <stdlib.h>
#include <cmath>

std::string Serialize_SensorData(const std::string &device_id, const MPU_SensorData &data, int health_state) {
    cJSON *root = cJSON_CreateObject();
    if (!root) return "";

    // ── Existing fields (kept unchanged for backward compatibility) ──────────
    cJSON_AddStringToObject(root, "device_id", device_id.c_str());
    cJSON_AddNumberToObject(root, "timestamp", data.timestamp);
    cJSON_AddNumberToObject(root, "transformer_temp", data.transformer_temp);
    cJSON_AddNumberToObject(root, "ambient_temp", data.ambient_temp);
    cJSON_AddNumberToObject(root, "humidity", data.humidity);
    cJSON_AddNumberToObject(root, "current_r", data.current_r);
    cJSON_AddNumberToObject(root, "current_y", data.current_y);
    cJSON_AddNumberToObject(root, "current_b", data.current_b);
    cJSON_AddNumberToObject(root, "accel_x", data.accel_x);
    cJSON_AddNumberToObject(root, "accel_y", data.accel_y);
    cJSON_AddNumberToObject(root, "accel_z", data.accel_z);
    cJSON_AddNumberToObject(root, "gyro_x", data.gyro_x);
    cJSON_AddNumberToObject(root, "gyro_y", data.gyro_y);
    cJSON_AddNumberToObject(root, "gyro_z", data.gyro_z);
    cJSON_AddBoolToObject(root, "relay_r", data.relay_r);
    cJSON_AddBoolToObject(root, "relay_y", data.relay_y);
    cJSON_AddBoolToObject(root, "relay_b", data.relay_b);
    cJSON_AddNumberToObject(root, "health_state", health_state);

    // ── New telemetry fields ─────────────────────────────────────────────────
    // Phase voltages (from voltage sensor, or simulation)
    cJSON_AddNumberToObject(root, "phase_r_voltage", data.voltage_r);
    cJSON_AddNumberToObject(root, "phase_y_voltage", data.voltage_y);
    cJSON_AddNumberToObject(root, "phase_b_voltage", data.voltage_b);

    // Phase currents (aliased from existing current fields)
    cJSON_AddNumberToObject(root, "phase_r_current", data.current_r);
    cJSON_AddNumberToObject(root, "phase_y_current", data.current_y);
    cJSON_AddNumberToObject(root, "phase_b_current", data.current_b);

    // Temperature & humidity
    cJSON_AddNumberToObject(root, "transformer_oil_temperature", data.transformer_temp);
    cJSON_AddNumberToObject(root, "ambient_temperature", data.ambient_temp);
    cJSON_AddNumberToObject(root, "ambient_humidity", data.humidity);

    // Vibration magnitude: |total_acc - 1g| expressed in raw integer units (x1,000,000)
    float total_acc = std::sqrt(data.accel_x * data.accel_x +
                                data.accel_y * data.accel_y +
                                data.accel_z * data.accel_z);
    float vibration_g = std::abs(total_acc - 1.0f);
    int vibration_value = (int)(vibration_g * 1000000.0f);
    cJSON_AddNumberToObject(root, "vibration_value", vibration_value);

    // Relay status (1 = energised/closed, 0 = tripped/open)
    cJSON_AddNumberToObject(root, "relay_r_status", data.relay_r ? 1 : 0);
    cJSON_AddNumberToObject(root, "relay_y_status", data.relay_y ? 1 : 0);
    cJSON_AddNumberToObject(root, "relay_b_status", data.relay_b ? 1 : 0);

    // Trip status (inverse of relay: relay OFF means phase is tripped)
    int trip_r = data.relay_r ? 0 : 1;
    int trip_y = data.relay_y ? 0 : 1;
    int trip_b = data.relay_b ? 0 : 1;
    cJSON_AddNumberToObject(root, "trip_r_status", trip_r);
    cJSON_AddNumberToObject(root, "trip_y_status", trip_y);
    cJSON_AddNumberToObject(root, "trip_b_status", trip_b);

    // Temporary trip mirrors trip status (same relay latch, no separate register on MCU)
    cJSON_AddNumberToObject(root, "temporary_trip_r", trip_r);
    cJSON_AddNumberToObject(root, "temporary_trip_y", trip_y);
    cJSON_AddNumberToObject(root, "temporary_trip_b", trip_b);

    // Master trip: active if any single phase is tripped
    int master_trip = (trip_r || trip_y || trip_b) ? 1 : 0;
    cJSON_AddNumberToObject(root, "master_trip_status", master_trip);

    char *raw_json = cJSON_PrintUnformatted(root);
    std::string result(raw_json);

    free(raw_json);
    cJSON_Delete(root);
    return result;
}

std::string Serialize_SystemStatus(const std::string &device_id, bool online) {
    cJSON *root = cJSON_CreateObject();
    if (!root) return "";

    cJSON_AddStringToObject(root, "device_id", device_id.c_str());
    cJSON_AddStringToObject(root, "status", online ? "ONLINE" : "OFFLINE");
    cJSON_AddNumberToObject(root, "timestamp", time(NULL));

    char *raw_json = cJSON_PrintUnformatted(root);
    std::string result(raw_json);

    free(raw_json);
    cJSON_Delete(root);
    return result;
}

std::string Serialize_Event(const std::string &device_id, const std::string &event_type, const std::string &details) {
    cJSON *root = cJSON_CreateObject();
    if (!root) return "";

    cJSON_AddStringToObject(root, "device_id", device_id.c_str());
    cJSON_AddStringToObject(root, "event", event_type.c_str());
    cJSON_AddStringToObject(root, "details", details.c_str());
    cJSON_AddNumberToObject(root, "timestamp", time(NULL));

    char *raw_json = cJSON_PrintUnformatted(root);
    std::string result(raw_json);

    free(raw_json);
    cJSON_Delete(root);
    return result;
}
