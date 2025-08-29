// For Integrated
#include "project_app.h"

const char MQTT_BROKER_PUB[] = "mqtt://192.168.43.3:1883";
const char MQTT_CLIENTID_PUB[] = "Topdown_Pub";
const char base_topic_PUB[] = "Test/";
const char MQTT_USERNAME_PUB[] = "Topdown";  // Replace with actual username
const char MQTT_PASSWORD_PUB[] = "123";  // Replace with actual password

void *mqttpub_thr_fcn(void * ptr)
{
    char topic[100];
    int rc;

    MQTTClient mqtt_client;
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    MQTTClient_deliveryToken token;
    MQTTClient_create(&mqtt_client, MQTT_BROKER_PUB, MQTT_CLIENTID_PUB, MQTTCLIENT_PERSISTENCE_NONE, NULL);

    conn_opts.username = MQTT_USERNAME_PUB;  // Set the username
    conn_opts.password = MQTT_PASSWORD_PUB;  // Set the password
    // Set up connection options
    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;
    
    while ((rc = MQTTClient_connect(mqtt_client, &conn_opts)) != MQTTCLIENT_SUCCESS)
    {
        printf("Failed to connect, return code %d\n", rc);
        // exit(EXIT_FAILURE);
    }
    sprintf(topic, base_topic_PUB, (char*)ptr);
    printf("MQTT TOPIC: %s\n", topic);
    MQTTClient_message pubmsg = MQTTClient_message_initializer;


    while (1)
    {
        pthread_mutex_lock(&data_machine_cond_mutex); 
        pthread_cond_wait(&data_machine_cond, &data_machine_cond_mutex);

        cJSON *json = cJSON_CreateObject();
        cJSON_AddStringToObject(json, "State", "test");
        cJSON_AddNumberToObject(json, "value", st_machine_shared);
        char *json_payload = cJSON_Print(json);
        pubmsg.payload = json_payload;
        pubmsg.payloadlen = strlen(json_payload);
        pubmsg.qos = 0;
        pubmsg.retained = 0;
        MQTTClient_publishMessage(mqtt_client, topic, &pubmsg, &token);
        printf("Publish to %s\n", topic);
        cJSON_free(json);   
        pthread_mutex_unlock(&data_machine_cond_mutex);     
    }
    // Disconnect and clean up
    MQTTClient_destroy(mqtt_client);
}