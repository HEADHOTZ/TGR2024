#include "iot_app.h"

pthread_mutex_t data_cond_mutex;
pthread_cond_t data_cond;
char shared_value[20] = "";

int main(int argc, char *argv[])
{
    pthread_t mqtt_thr, db_thr;

    // prepare IPC objects
    pthread_mutex_init(&data_cond_mutex, NULL);
    pthread_cond_init(&data_cond, NULL);

    // initialize threads
    pthread_create(&mqtt_thr, NULL, mqtt_thr_fcn,NULL);
    pthread_create(&db_thr, NULL, db_thr_fcn,NULL);
    
    pthread_join(mqtt_thr, NULL);
    pthread_join(db_thr, NULL);
}