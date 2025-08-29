#include "project_app.h"

pthread_mutex_t data_machine_cond_mutex;
pthread_cond_t data_machine_cond;
int st_machine_shared;

pthread_mutex_t status_cond_mutex;
pthread_cond_t status_cond;
char status_shared[];

pthread_mutex_t sound_cond_mutex;
pthread_cond_t sound_cond;
bool st_sound_shared;

pthread_mutex_t status_sound_cond_mutex;
pthread_cond_t status_sound_cond;
char status_sound_shared[];

int main(int argc, char *argv[])
{
    pthread_t mqttsub_thr, mqttpub_thr, sound_thr, db_thr;
    
    // prepare IPC objects  
    pthread_mutex_init(&data_machine_cond_mutex, NULL);
    pthread_cond_init(&data_machine_cond, NULL);

    pthread_mutex_init(&status_cond_mutex, NULL);
    pthread_cond_init(&status_cond, NULL);   

    pthread_mutex_init(&sound_cond_mutex, NULL);
    pthread_cond_init(&sound_cond, NULL);

    pthread_mutex_init(&status_sound_cond_mutex, NULL);
    pthread_cond_init(&status_sound_cond, NULL);
       
    // initialize threads
    pthread_create(&mqttpub_thr, NULL, mqttpub_thr_fcn, NULL);
    pthread_create(&mqttsub_thr, NULL, mqttsub_thr_fcn, NULL);
    pthread_create(&sound_thr, NULL, audio_thr_fcn, NULL);
    pthread_create(&db_thr, NULL, db_thr_fcn, NULL);
    
    pthread_join(mqttpub_thr, NULL);
    pthread_join(mqttsub_thr, NULL);
    pthread_join(sound_thr, NULL);
    pthread_join(db_thr, NULL);
}