// For connection without User and password
#include "project_app.h"

// const char MQTT_BROKER_SUB[] = "mqtt://192.168.137.163:1883";
const char MQTT_BROKER_SUB[] = "mqtt://192.168.43.3:1883";
const char MQTT_CLIENTID_SUB[] = "Topdown_Sub";
const char base_topic_SUB[] = "Test/";
const char MQTT_USERNAME_SUB[] = "Topdown";  // Replace with actual username
const char MQTT_PASSWORD_SUB[] = "123";  // Replace with actual password
#define QOS         1                           // Quality of Service level
#define TIMEOUT     10000L                      // Timeout in milliseconds  

volatile int running = 1;
MQTTClient client;

// Signal handler for graceful shutdown
void handle_signal(int sig) {
    running = 0;
}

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
        cJSON *check_item = cJSON_GetObjectItemCaseSensitive(json, "Machine");
        if (cJSON_IsString(check_item) && (check_item->valuestring != NULL)) {
            printf("Machine");
            // Compare the value of "check" with "Mem"
            if(strcmp(check_item->valuestring, "Start") == 0)
            {   
                pthread_mutex_lock(&data_machine_cond_mutex);
                pthread_cond_signal(&data_machine_cond);
                st_machine_shared = true;
                pthread_mutex_unlock(&data_machine_cond_mutex);
                
                pthread_mutex_lock(&status_cond_mutex);
                pthread_cond_signal(&status_cond);
                strcpy(status_shared, "Mqtt_Start");
                pthread_mutex_unlock(&status_cond_mutex);                
            }
            if(strcmp(check_item->valuestring, "Stop") == 0)
            {
                pthread_mutex_lock(&data_machine_cond_mutex);
                pthread_cond_signal(&data_machine_cond);
                st_machine_shared = false;
                pthread_mutex_unlock(&data_machine_cond_mutex);

                pthread_mutex_lock(&status_cond_mutex);
                pthread_cond_signal(&status_cond);
                strcpy(status_shared, "Mqtt_Stop");
                pthread_mutex_unlock(&status_cond_mutex);                 
            }
        }
        // Free JSON object
        cJSON_Delete(json);
    }

    // Clean up the message
    MQTTClient_freeMessage(&message);
    MQTTClient_free(topicName);
    return 1; // Return 1 to indicate successful handling of the message
}

void *mqttsub_thr_fcn(void *ptr)
{
   MQTTClient client;
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    int rc;

    // Initialize the MQTT client
    MQTTClient_create(&client, MQTT_BROKER_SUB, MQTT_CLIENTID_SUB, MQTTCLIENT_PERSISTENCE_NONE, NULL);

    // Set username and password
    conn_opts.username = MQTT_USERNAME_SUB;
    conn_opts.password = MQTT_PASSWORD_SUB;

    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;

    // Set the messageArrived callback
    MQTTClient_setCallbacks(client, NULL, NULL, messageArrived, NULL);
    // Connect to the broker
    while ((rc = MQTTClient_connect(client, &conn_opts)) != MQTTCLIENT_SUCCESS) {
        printf("Failed to connect, return code %d\n", rc);
    }

    // Subscribe to the topic
    printf("Subscribing to topic %s for client %s using QoS%d\n\n", base_topic_SUB, MQTT_CLIENTID_SUB, QOS);
    MQTTClient_subscribe(client, base_topic_SUB, QOS);

    // Keep the program running to receive messages
    printf("Waiting for messages...\n");
    while(1) {
        usleep(100000);
    }

    // Disconnect the client and clean up
    MQTTClient_disconnect(client, 10000);
    MQTTClient_destroy(&client);
    return rc;
}