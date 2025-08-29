#ifndef PROJECT_APP_H
#define PROJECT_APP_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>
#include <cjson/cJSON.h>
#include <string.h>
#include <MQTTClient.h>

extern pthread_mutex_t data_machine_cond_mutex;
extern pthread_cond_t data_machine_cond;
extern int st_machine_shared;

extern pthread_mutex_t sound_cond_mutex;
extern pthread_cond_t sound_cond;
extern bool st_sound_shared;

extern pthread_mutex_t status_cond_mutex;
extern pthread_cond_t status_cond;
extern char status_shared[];

extern pthread_mutex_t status_sound_cond_mutex;
extern pthread_cond_t status_sound_cond;
extern char status_sound_shared[];


void *mqttpub_thr_fcn(void * ptr);
void *mqttsub_thr_fcn(void * ptr);
void *audio_thr_fcn(void * ptr);
void *db_thr_fcn(void * ptr);

#endif