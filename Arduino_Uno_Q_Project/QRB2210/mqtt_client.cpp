#include "mqtt_client.h"
#include <MQTTClient.h>
#include <iostream>

static MQTTClient client = NULL;
static MQTT_MsgCallback incoming_callback = NULL;
static bool is_connected = false;

static void conn_lost(void *context, char *cause) {
    (void)context;
    std::cerr << "[MQTT] Connection lost! Reason: " << (cause ? cause : "unknown") << std::endl;
    is_connected = false;
}

static int msg_arrvd(void *context, char *topicName, int topicLen, MQTTClient_message *message) {
    (void)context;
    (void)topicLen;
    if (incoming_callback && message) {
        std::string topic(topicName);
        std::string payload((char*)message->payload, message->payloadlen);
        incoming_callback(topic, payload);
    }
    MQTTClient_freeMessage(&message);
    MQTTClient_free(topicName);
    return 1;
}

static void del_comp(void *context, MQTTClient_deliveryToken dt) {
    (void)context;
    (void)dt;
}

bool MQTT_Init(const std::string &server_url, const std::string &client_id,
              const std::string &username, const std::string &password,
              const std::string &ca_path) {
    (void)username; // Passed inside Connect opts
    (void)password;
    (void)ca_path;

    int rc = MQTTClient_create(&client, server_url.c_str(), client_id.c_str(),
                               MQTTCLIENT_PERSISTENCE_NONE, NULL);
    if (rc != MQTTCLIENT_SUCCESS) {
        std::cerr << "[MQTT] Failed to create client context, code: " << rc << std::endl;
        return false;
    }

    MQTTClient_setCallbacks(client, NULL, conn_lost, msg_arrvd, del_comp);
    return true;
}

bool MQTT_Connect(void) {
    if (!client) return false;

    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    MQTTClient_SSLOptions ssl_opts = MQTTClient_SSLOptions_initializer;

    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;
    conn_opts.username = "uno_q_device";
    conn_opts.password = "merylmeryl";

    // Set secure TLS options
    ssl_opts.trustStore = "/etc/ssl/certs/ca-certificates.crt";
    ssl_opts.enableServerCertAuth = 1;
    conn_opts.ssl = &ssl_opts;

    int rc = MQTTClient_connect(client, &conn_opts);
    if (rc != MQTTCLIENT_SUCCESS) {
        std::cerr << "[MQTT] TLS Connection failed, code: " << rc << std::endl;
        is_connected = false;
        return false;
    }

    std::cout << "[MQTT] TLS Connection established to HiveMQ Cloud!" << std::endl;
    is_connected = true;
    return true;
}

void MQTT_Disconnect(void) {
    if (client && is_connected) {
        MQTTClient_disconnect(client, 10000);
        MQTTClient_destroy(&client);
        is_connected = false;
    }
}

bool MQTT_Publish(const std::string &topic, const std::string &payload) {
    if (!client || !is_connected) return false;

    MQTTClient_message pubmsg = MQTTClient_message_initializer;
    pubmsg.payload = (void*)payload.c_str();
    pubmsg.payloadlen = payload.length();
    pubmsg.qos = 1; // QoS 1: Guaranteed delivery
    pubmsg.retained = 0;

    MQTTClient_deliveryToken token;
    int rc = MQTTClient_publishMessage(client, topic.c_str(), &pubmsg, &token);
    if (rc != MQTTCLIENT_SUCCESS) {
        std::cerr << "[MQTT] Message publish failed, code: " << rc << std::endl;
        return false;
    }

    rc = MQTTClient_waitForCompletion(client, token, 2000);
    return (rc == MQTTCLIENT_SUCCESS);
}

bool MQTT_Subscribe(const std::string &topic, MQTT_MsgCallback callback) {
    if (!client || !is_connected) return false;

    incoming_callback = callback;
    int rc = MQTTClient_subscribe(client, topic.c_str(), 1);
    if (rc != MQTTCLIENT_SUCCESS) {
        std::cerr << "[MQTT] Failed to subscribe to: " << topic << ", code: " << rc << std::endl;
        return false;
    }
    return true;
}

bool MQTT_IsConnected(void) {
    return is_connected;
}

void MQTT_Process(void) {
    // Paho runs networking inside its own threads; no processing needed
}
