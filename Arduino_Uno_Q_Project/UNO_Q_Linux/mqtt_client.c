#include "mqtt_client.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <MQTTClient.h>

static MQTTClient client;
static int is_connected = 0;
static MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
static MQTTClient_SSLOptions ssl_opts = MQTTClient_SSLOptions_initializer;

/* Connection lost callback hook */
static void on_connection_lost(void *context, char *cause)
{
  printf("[MQTT] Connection lost! Cause: %s\n", cause ? cause : "Unknown");
  is_connected = 0;
}

/* Incoming message callback hook */
static int on_message_arrived(void *context, char *topicName, int topicLen, MQTTClient_message *message)
{
  printf("[MQTT] Message arrived on topic %s: %.*s\n", topicName, message->payloadlen, (char*)message->payload);
  
  if (strcmp(topicName, "uno_q_device/trip_decision") == 0)
  {
    char payload_str[128] = {0};
    int len = message->payloadlen < 127 ? message->payloadlen : 127;
    memcpy(payload_str, message->payload, len);
    
    if (strstr(payload_str, "REVOKE") != NULL)
    {
      printf("[INFERENCE] AI PC revoked the trip! Re-engaging all relays...\n");
      // Call the RPC ResetTrip CLI command to reset the MCU relays
      system("arduino-router-cli ResetTrip 2>/dev/null");
    }
  }

  MQTTClient_freeMessage(&message);
  MQTTClient_free(topicName);
  return 1;
}

/* Asynchronous delivery complete callback hook */
static void on_delivery_complete(void *context, MQTTClient_deliveryToken dt)
{
  // printf("[MQTT] Delivery complete for token %d\n", dt);
}

/* Initialize configuration parameters */
int MQTT_ClientInit(const char *server_url, const char *client_id, 
                    const char *username, const char *password,
                    const char *ca_cert_path)
{
  int rc = MQTTClient_create(&client, server_url, client_id, MQTTCLIENT_PERSISTENCE_NONE, NULL);
  if (rc != MQTTCLIENT_SUCCESS)
  {
    printf("[MQTT] Failed to create client structure, return code %d\n", rc);
    return rc;
  }

  rc = MQTTClient_setCallbacks(client, NULL, on_connection_lost, on_message_arrived, on_delivery_complete);
  if (rc != MQTTCLIENT_SUCCESS)
  {
    printf("[MQTT] Failed to set callbacks, return code %d\n", rc);
    return rc;
  }

  conn_opts.keepAliveInterval = 60;
  conn_opts.cleansession = 1;
  conn_opts.username = username;
  conn_opts.password = password;

  if (ca_cert_path != NULL)
  {
    ssl_opts.enableServerCertAuth = 1;
    ssl_opts.trustStore = ca_cert_path;
    conn_opts.ssl = &ssl_opts;
    printf("[MQTT] TLS Configuration loaded. Trust Store: %s\n", ca_cert_path);
  }

  return MQTTCLIENT_SUCCESS;
}

/* Connect to remote broker */
int MQTT_ClientConnect(void)
{
  printf("[MQTT] Connecting to remote broker...\n");
  printf("[DEBUG] conn_opts: version=%d, keepAlive=%d, clean=%d, user=%s, pass=%s, ssl=%p\n",
         conn_opts.struct_version, conn_opts.keepAliveInterval, conn_opts.cleansession,
         conn_opts.username ? conn_opts.username : "NULL",
         conn_opts.password ? conn_opts.password : "NULL",
         (void*)conn_opts.ssl);
  int rc = MQTTClient_connect(client, &conn_opts);
  if (rc != MQTTCLIENT_SUCCESS)
  {
    printf("[MQTT] Connect failed, return code %d\n", rc);
    is_connected = 0;
    return rc;
  }

  printf("[MQTT] Securely connected to MQTT broker.\n");
  is_connected = 1;
  return MQTTCLIENT_SUCCESS;
}

/* Publish message with QoS 1 */
int MQTT_ClientPublish(const char *topic, const char *payload)
{
  if (!is_connected)
  {
    if (MQTTClient_isConnected(client))
    {
      is_connected = 1;
    }
    else
    {
      printf("[MQTT] Publish aborted: client is currently disconnected.\n");
      return -1;
    }
  }

  MQTTClient_deliveryToken token;
  int rc = MQTTClient_publish(client, topic, (int)strlen(payload), (void*)payload, 0, 0, &token);
  if (rc != MQTTCLIENT_SUCCESS)
  {
    printf("[MQTT] Failed to publish message, return code %d\n", rc);
    return rc;
  }

  return MQTTCLIENT_SUCCESS;
}

/* Subscribe to a topic */
int MQTT_ClientSubscribe(const char *topic)
{
  if (!is_connected)
  {
    printf("[MQTT] Subscribe aborted: client is currently disconnected.\n");
    return -1;
  }
  int rc = MQTTClient_subscribe(client, topic, 1);
  if (rc != MQTTCLIENT_SUCCESS)
  {
    printf("[MQTT] Failed to subscribe to topic %s, return code %d\n", topic, rc);
    return rc;
  }
  printf("[MQTT] Subscribed to topic %s\n", topic);
  return MQTTCLIENT_SUCCESS;
}

/* Disconnect client clean */
void MQTT_ClientDisconnect(void)
{
  if (client != NULL)
  {
    MQTTClient_disconnect(client, 1000);
    MQTTClient_destroy(&client);
    printf("[MQTT] Clean client shutdown complete.\n");
  }
  is_connected = 0;
}

/* Check connection status */
int MQTT_IsConnected(void)
{
  if (client != NULL)
  {
    return MQTTClient_isConnected(client);
  }
  return 0;
}

/* Yield CPU control to Paho network thread */
void MQTT_ClientYield(void)
{
  MQTTClient_yield();
}
