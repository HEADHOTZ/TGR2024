#include "project_app.h"
#include <alsa/asoundlib.h>
#include <sndfile.h>  // สำหรับการบันทึกเป็นไฟล์ WAV
// #include "upload_files.c"

#define THRESHOLD 400.0
#define BUFFER_SIZE 4800
#define DEFAULT_DEVICE "plughw:2,0"
#define DEFAULT_RATE 48000

void *audio_thr_fcn(void * ptr)
{
    int err;
    short buf[BUFFER_SIZE];
    snd_pcm_t *capture_handle;
    bool is_sound_active = false;
    char time_string[9];
    int i = 1;  // Initialize the file counter for naming
    char file_name[100];  // Array to store filename
    const char *url = "http://192.168.43.3:5000/upload";

    // กำหนดค่าเริ่มต้น
    const char *device = DEFAULT_DEVICE;
    unsigned int rate = DEFAULT_RATE;

    // เปิดอุปกรณ์เสียง
    if ((err = snd_pcm_open(&capture_handle, device, SND_PCM_STREAM_CAPTURE, 0)) < 0) {
        fprintf(stderr, "Cannot open audio device %s (%s)\n", device, snd_strerror(err));
        exit(1);
    }

    // ตั้งค่า hardware parameters
    snd_pcm_hw_params_t *params;
    snd_pcm_hw_params_alloca(&params);
    snd_pcm_hw_params_any(capture_handle, params);
    snd_pcm_hw_params_set_access(capture_handle, params, SND_PCM_ACCESS_RW_INTERLEAVED);
    snd_pcm_hw_params_set_format(capture_handle, params, SND_PCM_FORMAT_S16_LE);
    snd_pcm_hw_params_set_rate_near(capture_handle, params, &rate, 0);
    snd_pcm_hw_params_set_channels(capture_handle, params, 1);
    snd_pcm_hw_params(capture_handle, params);

    // เริ่มการทำงาน
    snd_pcm_prepare(capture_handle);

    // ตัวแปรเพื่อเก็บข้อมูลไฟล์ WAV
    SF_INFO sf_info;
    sf_info.channels = 1;
    sf_info.samplerate = rate;
    sf_info.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;
    SNDFILE *sndfile = NULL;

    // วนลูปอ่านข้อมูลเสียงและบันทึกเฉพาะเวลามีเสียง
    while (1) {
        err = snd_pcm_readi(capture_handle, buf, BUFFER_SIZE);
        if (err != BUFFER_SIZE) {
            snd_pcm_prepare(capture_handle);
            continue;
        }

        // คำนวณค่าเฉลี่ยระดับเสียง
        float avg_val = 0.0;
        for (int j = 0; j < BUFFER_SIZE; j++) {
            avg_val += abs(buf[j]);
        }
        avg_val /= BUFFER_SIZE;

        // รับเวลาปัจจุบัน
        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        strftime(time_string, sizeof(time_string), "%Hx%Mx%S", t);
        
        // ตรวจจับเสียงและบันทึกเสียง
        if (avg_val > THRESHOLD) {
            if (!is_sound_active) {
                // สร้างชื่อไฟล์ใหม่เมื่อมีการตรวจพบเสียง
                sprintf(file_name, "record%s.wav", time_string);
                i++;  // เพิ่มตัวนับไฟล์สำหรับชื่อถัดไป

                printf("\nsound detected at %s\n", time_string);
                if (sndfile == NULL) {
                    sndfile = sf_open(file_name, SFM_WRITE, &sf_info);
                    
                    if (sndfile == NULL) {
                        fprintf(stderr, "Error opening WAV file: %s\n", sf_strerror(sndfile));
                        exit(1);
                    }
                }
                pthread_mutex_lock(&status_sound_cond_mutex);
				pthread_cond_signal(&status_sound_cond);
				strcpy(status_sound_shared,"Detect");
				pthread_mutex_unlock(&status_sound_cond_mutex);	
                printf("record start\n");
                is_sound_active = true;
            }
            if (sndfile != NULL) {
                sf_write_short(sndfile, buf, BUFFER_SIZE);
            }
        } else {
            if (is_sound_active) {
                // หยุดบันทึกเมื่อเสียงเงียบ
                printf("\nsound silent at %s\n", time_string);
                if (sndfile != NULL) {
                    sf_close(sndfile);  // ปิดไฟล์เมื่อหยุดบันทึก
                    printf("record end\n");
                    sndfile = NULL;

                    char command[200];
                    sprintf(command, "./upload %s %s",url, file_name);

                    system(command);
                    // upload_file(file_name);
                }
				pthread_mutex_lock(&status_sound_cond_mutex);
				pthread_cond_signal(&status_sound_cond);
				strcpy(status_sound_shared,"Detect");
				pthread_mutex_unlock(&status_sound_cond_mutex);	
                is_sound_active = false;
            }
        }
    }

    // ปิดไฟล์และอุปกรณ์เสียง
    if (sndfile != NULL) {
        sf_close(sndfile);
    }
    snd_pcm_close(capture_handle);
    return 0;
}

// #include "project_app.h"
// #include <alsa/asoundlib.h>

// #define THRESHOLD 10

// void *audio_thr_fcn(void *ptr)
// {
// 	int i;
// 	int err;
// 	short buf[9600];
// 	snd_pcm_t *capture_handle;
// 	snd_pcm_hw_params_t *hw_params;
// 	snd_pcm_sw_params_t *sw_params;

// 	bool state_sound = false;

// 	//time setting
// 	time_t current_time;	
// 	struct tm*timeinfo;
// 	time(&current_time);
// 	timeinfo = localtime(&current_time);
	
// 	// initialize sound
// 	while ((err = snd_pcm_open(&capture_handle, "plughw:2,0", SND_PCM_STREAM_CAPTURE, 0)) < 0) {
// 		fprintf (stderr, "cannot open audio device %s (%s)\n", 48000, snd_strerror (err));

// 	} 
// 	printf("snd_pcm_open OK\n");
	
// 	snd_pcm_hw_params_alloca(&hw_params);
// 	snd_pcm_sw_params_alloca(&sw_params);

// 	unsigned int rate = 48000;
//     unsigned int channels = 1;
//     snd_pcm_hw_params_any(capture_handle, hw_params);
//     snd_pcm_hw_params_set_access(capture_handle, hw_params, SND_PCM_ACCESS_RW_INTERLEAVED);
//     snd_pcm_hw_params_set_format(capture_handle, hw_params, SND_PCM_FORMAT_S16_LE);
//     snd_pcm_hw_params_set_rate_near(capture_handle, hw_params, &rate, 0);
//     snd_pcm_hw_params_set_channels(capture_handle, hw_params, channels);
//     snd_pcm_hw_params(capture_handle, hw_params);
//     printf("HW init ok\n");

// 	snd_pcm_sw_params_current(capture_handle, sw_params);
//     snd_pcm_sw_params_set_start_threshold(capture_handle, sw_params, 0);
//     snd_pcm_sw_params(capture_handle, sw_params);
// 	printf("SW init ok\n");

// 	// Start the audio stream
//     if ((err = snd_pcm_prepare(capture_handle)) < 0) {
//        	fprintf(stderr, "unable to prepare audio stream: %s\n", snd_strerror(err));
//        	exit(1);
//     }
	
// 	while (1)
// 	{
// 	// loop reading sound data
// 	for (i = 0; i < 1000; ++i) {
// 		if ((err = snd_pcm_readi(capture_handle, buf, 4800)) != 4800) {
// 			fprintf (stderr, "read from audio interface failed (%s)\n", snd_strerror (err));
// 			exit (1);
// 		}
// 		float avg_val = 0.0;
// 		for (int j=0; j < 4800; j++) {
// 			avg_val += abs(buf[j]);
// 		}
// 		avg_val /= 4800;
// 		// printf("snd_pcm_readi %f\n", avg_val);
		
// 		if(avg_val > THRESHOLD && state_sound == false)
// 		{
// 		//time setting
// 		time_t current_time;	
// 		struct tm*timeinfo;
// 		time(&current_time);
// 		timeinfo = localtime(&current_time);
// 		printf("\nsound detected at %02d:%02d:%02d\n",timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
// 		state_sound = true;

// 		pthread_mutex_lock(&status_sound_cond_mutex);
// 		pthread_cond_signal(&status_sound_cond);
// 		strcpy(status_sound_shared,"Detect");
// 		pthread_mutex_unlock(&status_sound_cond_mutex);		

// 		pthread_mutex_lock(&sound_cond_mutex);
// 		pthread_cond_signal(&sound_cond);
// 		st_sound_shared = true;
// 		pthread_mutex_unlock(&sound_cond_mutex);

// 		// printf("snd_pcm_readi %f\n", avg_val);
// 		}
// 		else if(avg_val < THRESHOLD && state_sound == true)
// 		{
// 		//time setting
// 		time_t current_time;	
// 		struct tm*timeinfo;
// 		time(&current_time);
// 		timeinfo = localtime(&current_time);
// 		printf("sound silent at %02d:%02d:%02d\n",timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
// 		state_sound = false;

// 		pthread_mutex_lock(&status_sound_cond_mutex);
// 		pthread_cond_signal(&status_sound_cond);
// 		strcpy(status_sound_shared,"Silient");
// 		pthread_mutex_unlock(&status_sound_cond_mutex);		
		
// 		pthread_mutex_lock(&sound_cond_mutex);
// 		pthread_cond_signal(&sound_cond);
// 		st_sound_shared = false;
// 		pthread_mutex_unlock(&sound_cond_mutex);
// 		}
// 	} 
// }
// 	snd_pcm_close(capture_handle);
// 	snd_pcm_hw_params_free(hw_params);
// 	snd_pcm_sw_params_free(sw_params);
// 	exit (0);
// }