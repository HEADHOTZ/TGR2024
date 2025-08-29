#include "sound_app.h"
#include "Freq.h"
#include <limits.h>

void *fft_thr_fcn(void *ptr) {
    // setup
    static double tmp_buf[4096];
    static double freq_buf[4096];
    static double frequencies[2048];
    static double top3[3];

    while(1) {
        // loop
        pthread_mutex_lock(&data_cond_mutex);
        pthread_cond_wait(&data_cond, &data_cond_mutex);
        printf("Start processing\n");
        for (int i=0; i < 4096; i++) {
            tmp_buf[i] = (double)shared_buf[i]/SHRT_MAX;
        }
        Freq(tmp_buf, 48000, frequencies, freq_buf, top3);
        
        pthread_mutex_unlock(&data_cond_mutex);
    }
}