#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#include <MQTTClient.h>

#define ADDRESS     "broker.emqx.io:1883" // Broker address
#define CLIENTID    "TGR2024_Bunyakorn"          // Unique client ID
#define TOPIC       "tgr2024/team/topdown"      // Topic to subscribe to
#define QOS         1                           // Quality of Service level
#define TIMEOUT     10000L                      // Timeout in milliseconds

// Callback function for received messages
int messageArrived(void *context, char *topicName, int topicLen, MQTTClient_message *message) {
    // Convert payload to string
    char* payload = (char*)message->payload;

    // Parse JSON
    cJSON *json = cJSON_Parse(payload);
    if (json == NULL) {
        printf("Error parsing JSON\n");
    } else {
        // Get the value of the "check" key
        cJSON *check_item = cJSON_GetObjectItemCaseSensitive(json, "check");
        if (cJSON_IsString(check_item) && (check_item->valuestring != NULL)) {
            // Compare the value of "check" with "Mem"
            if (strcmp(check_item->valuestring, "MemTot") == 0) {
                return ("MemTotal:");
            }
            else if (strcmp(check_item->valuestring, "MemFre") == 0)
            {
                return ("MemFree:");
            }
            else if (strcmp(check_item->valuestring, "MemAva") == 0)
            {
                return ("MemAvailable:");
            }          
        } else {
            printf("No valid 'check' key found in JSON\n");
        }
        // Free JSON object
        cJSON_Delete(json);
    }

    // Clean up the message
    MQTTClient_freeMessage(&message);
    MQTTClient_free(topicName);
    return 1; // Return 1 to indicate successful handling of the message
}

int main(int argc, char* argv[]) {
    MQTTClient client;
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    int rc;

    // Initialize the MQTT client
    MQTTClient_create(&client, ADDRESS, CLIENTID, MQTTCLIENT_PERSISTENCE_NONE, NULL);
    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;

    // Set the messageArrived callback
    MQTTClient_setCallbacks(client, NULL, NULL, messageArrived, NULL);

    // Connect to the broker
    if ((rc = MQTTClient_connect(client, &conn_opts)) != MQTTCLIENT_SUCCESS) {
        printf("Failed to connect, return code %d\n", rc);
        exit(EXIT_FAILURE);
    }

    // Subscribe to the topic
    printf("Subscribing to topic %s for client %s using QoS%d\n\n", TOPIC, CLIENTID, QOS);
    MQTTClient_subscribe(client, TOPIC, QOS);

    // Keep the program running to receive messages
    printf("Waiting for messages...\n");
    while(1) {
    }

    // Disconnect the client and clean up
    MQTTClient_disconnect(client, 10000);
    MQTTClient_destroy(&client);
    return rc;
}
