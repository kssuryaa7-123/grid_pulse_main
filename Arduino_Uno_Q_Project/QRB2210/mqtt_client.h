#ifndef __MQTT_CLIENT_H__
#define __MQTT_CLIENT_H__

#include <string>

// Callback function definition for received messages
typedef void (*MQTT_MsgCallback)(const std::string &topic, const std::string &payload);

// Initialize MQTT Client options
bool MQTT_Init(const std::string &server_url, const std::string &client_id,
              const std::string &username, const std::string &password,
              const std::string &ca_path);

// Establish connection to secure cloud broker (TLS)
bool MQTT_Connect(void);

// Disconnect from the broker
void MQTT_Disconnect(void);

// Publish message payload to a topic using QoS 1 (guaranteed delivery)
bool MQTT_Publish(const std::string &topic, const std::string &payload);

// Subscribe to a topic and set message callback hook
bool MQTT_Subscribe(const std::string &topic, MQTT_MsgCallback callback);

// Return connection status check
bool MQTT_IsConnected(void);

// Process network thread routines
void MQTT_Process(void);

#endif /* __MQTT_CLIENT_H__ */
