#include "json_serializer.h"
#include <cjson/cJSON.h>
#include <time.h>
#include <stdlib.h>

char *JSON_SerializeTelemetry(const char *device_id, float temp, float hum,
                              float curr_r, float curr_y, float curr_b,
                              int rel_r, int rel_y, int rel_b)
{
  cJSON *root = cJSON_CreateObject();
  if (root == NULL)
  {
    return NULL;
  }

  // Populate json object
  cJSON_AddStringToObject(root, "device_id", device_id);
  cJSON_AddNumberToObject(root, "temperature", temp);
  cJSON_AddNumberToObject(root, "humidity", hum);
  cJSON_AddNumberToObject(root, "current_r", curr_r);
  cJSON_AddNumberToObject(root, "current_y", curr_y);
  cJSON_AddNumberToObject(root, "current_b", curr_b);
  cJSON_AddNumberToObject(root, "relay_r", rel_r);
  cJSON_AddNumberToObject(root, "relay_y", rel_y);
  cJSON_AddNumberToObject(root, "relay_b", rel_b);
  cJSON_AddNumberToObject(root, "timestamp", (double)time(NULL));

  // Print unformatted (compact) string
  char *json_str = cJSON_PrintUnformatted(root);
  
  // Cleanup object tree from memory
  cJSON_Delete(root);

  return json_str;
}
