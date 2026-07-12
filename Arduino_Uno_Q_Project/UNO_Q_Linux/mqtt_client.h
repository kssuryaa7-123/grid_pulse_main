#ifndef __MQTT_CLIENT_H__
#define __MQTT_CLIENT_H__

#include <stdint.h>

// Initialize MQTT Client (configures SSL/TLS, auto-reconnect, client options)
int MQTT_ClientInit(const char *server_url, const char *client_id, 
                    const char *username, const char *password,
                    const char *ca_cert_path);

// Connect to the secure broker (non-blocking / asynchronous start)
int MQTT_ClientConnect(void);

// Publish payload to a topic with QoS 1 (guaranteed delivery) and retry mechanisms
int MQTT_ClientPublish(const char *topic, const char *payload);

// Subscribe to a topic
int MQTT_ClientSubscribe(const char *topic);

// Disconnect from the broker and release client resources
void MQTT_ClientDisconnect(void);

// Returns 1 if connected to broker, 0 otherwise
int MQTT_IsConnected(void);

// Yield CPU control to Paho network thread
void MQTT_ClientYield(void);

#endif /* __MQTT_CLIENT_H__ */
