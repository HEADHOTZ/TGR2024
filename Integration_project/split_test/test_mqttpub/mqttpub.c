#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <MQTTClient.h>

const char MQTT_BROKER[] = "mqtt://192.168.137.163:1883";
const char MQTT_CLIENTID[] = "TGR2024_Bunyakorn";
const char base_topic[] = "Test/";
const char MQTT_USERNAME[] = "Topdown";  // Replace with actual username
const char MQTT_PASSWORD[] = "123";  // Replace with actual password

void mqtt_publish(const char *team_name, float value) {
    char topic[100];
    int rc;

    // Setup MQTT client
    MQTTClient mqtt_client;
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    MQTTClient_deliveryToken token;
    MQTTClient_create(&mqtt_client, MQTT_BROKER, MQTT_CLIENTID, MQTTCLIENT_PERSISTENCE_NONE, NULL);

    // Set up connection options
    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;
    conn_opts.username = MQTT_USERNAME;  // Set the username
    conn_opts.password = MQTT_PASSWORD;  // Set the password

    // Connect to the broker
    if ((rc = MQTTClient_connect(mqtt_client, &conn_opts)) != MQTTCLIENT_SUCCESS) {
        printf("Failed to connect, return code %d\n", rc);
        exit(EXIT_FAILURE);
    }

    // Format the topic
    sprintf(topic, base_topic, team_name);
    printf("MQTT TOPIC: %s\n", topic);

    // Prepare the plain text message
    MQTTClient_message pubmsg = MQTTClient_message_initializer;
    char payload[100];
    snprintf(payload, sizeof(payload), "Team: %s, Value: %.2f", team_name, value);
    
    pubmsg.payload = payload;
    pubmsg.payloadlen = strlen(payload);
    pubmsg.qos = 0;
    pubmsg.retained = 0;

    // Publish the message
    MQTTClient_publishMessage(mqtt_client, topic, &pubmsg, &token);
    printf("Published to %s with message: %s\n", topic, payload);

    // Disconnect and clean up
    MQTTClient_disconnect(mqtt_client, 1000);
    MQTTClient_destroy(mqtt_client);
}

int main() {
    // Example test
    mqtt_publish("Test", 20);
    return 0;
}
