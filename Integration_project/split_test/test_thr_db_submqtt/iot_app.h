#ifndef IOT_APP_H
#define IOT_APP_H

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <cjson/cJSON.h>

extern pthread_mutex_t data_cond_mutex;
extern pthread_cond_t data_cond;
extern char shared_value[20];

void *mqtt_thr_fcn(void *ptr);
void *db_thr_fcn(void *ptr);

#endif