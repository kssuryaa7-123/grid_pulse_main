#ifndef __JSON_SERIALIZER_H__
#define __JSON_SERIALIZER_H__

// Formats telemetry variables into a valid JSON string using cJSON
// Returns dynamically allocated string (must be freed by caller)
char *JSON_SerializeTelemetry(const char *device_id, float temp, float hum,
                              float curr_r, float curr_y, float curr_b,
                              int rel_r, int rel_y, int rel_b);

#endif /* __JSON_SERIALIZER_H__ */
