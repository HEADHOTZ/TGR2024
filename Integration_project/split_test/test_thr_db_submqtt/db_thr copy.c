#include "db_helper.h"
#include "iot_app.h"

int get_mem_free() {
    char text_mem[20] = "";
    FILE *fh = fopen("/proc/meminfo", "r");
    if (fh == NULL) {
        fprintf(stderr, "Error opening /proc/meminfo\n");
        return -1;
    }

    char buf[5000];
    size_t bytesRead = fread(buf, sizeof(char), sizeof(buf) - 1, fh);
    fclose(fh);
    if (bytesRead == 0) {
        fprintf(stderr, "Error reading /proc/meminfo\n");
        return -1;
    }
    buf[bytesRead] = '\0';

    char *tmp_buf = strtok(buf, "\n ");
    int mem_free_line = 0;
    int mem_free_size = 0;

    strcpy(text_mem, shared_value);
    strcat(text_mem, ":");
    while (tmp_buf) {
        if (!mem_free_line && strcmp(tmp_buf, text_mem) == 0) {
            mem_free_line = 1;
        } else if (mem_free_line) {
            mem_free_size = atoi(tmp_buf);
            break;
        }
        tmp_buf = strtok(NULL, "\n ");
    }

    return mem_free_size;
}

void *db_thr_fcn(void *ptr)
{
    while(1)
    {
        pthread_mutex_lock(&data_cond_mutex); 
        pthread_cond_wait(&data_cond, &data_cond_mutex);

        const char db_name[] = "/home/yo/mem_project.db";
        int mem_free_size = get_mem_free();
        dbase_init(db_name);
        dbase_append(db_name, shared_value,mem_free_size);    
        printf("%s %d\n", shared_value, mem_free_size);
        pthread_mutex_unlock(&data_cond_mutex);
    }
}