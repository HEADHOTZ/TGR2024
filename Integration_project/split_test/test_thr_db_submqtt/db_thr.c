#include "db_helper.h"
#include "iot_app.h"

// Define timezone offset (you might want to make this configurable)
#define TIMEZONE_OFFSET "+07:00"  // Adjust this to your timezone, e.g., "+07:00" for UTC+7

const char INIT_SQL_CMD[] = "CREATE TABLE IF NOT EXISTS data_table (\
    _id INTEGER PRIMARY KEY AUTOINCREMENT, \
    timestamp DATETIME DEFAULT (datetime('now', 'localtime')), \
    value1 TEXT, \
    value2 INTEGER \
)";

const char APPEND_SQL_CMD[] = "INSERT INTO data_table (value1, value2, timestamp) \
    VALUES (?, ?, datetime('now', 'localtime'))";

// Modified query to explicitly convert UTC to local time
const char QUERY_SQL_CMD[] = "SELECT datetime(timestamp, '" TIMEZONE_OFFSET "') AS local_timestamp, \
    value2 FROM data_table ORDER BY timestamp DESC LIMIT 1";


// initialize database
void dbase_init(const char *db_name) {
    sqlite3 *db;

    if (sqlite3_open(db_name, &db) != SQLITE_OK) {
        fprintf(stderr, "Error opening %s database\n", db_name);
        sqlite3_close(db);
        return;
    }
    
    // Set timezone environment variable
    char timezone_cmd[256];
    snprintf(timezone_cmd, sizeof(timezone_cmd), 
        "PRAGMA timezone_offset = '%s';", TIMEZONE_OFFSET);
    
    if (sqlite3_exec(db, timezone_cmd, NULL, NULL, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error setting timezone: %s\n", sqlite3_errmsg(db));
    }

    if (sqlite3_exec(db, INIT_SQL_CMD, NULL, NULL, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error executing %s: %s\n", INIT_SQL_CMD, sqlite3_errmsg(db)); 
        sqlite3_close(db);
        return;
    }
    sqlite3_close(db);
}

int dbase_append(const char *db_name, const char *value1, int value2) {
    sqlite3 *db;
    sqlite3_stmt *stmt;

    if (sqlite3_open(db_name, &db) != SQLITE_OK) {
        fprintf(stderr, "Error opening %s database\n", db_name);
        sqlite3_close(db);
        return -1;
    }

    // Set timezone
    char timezone_cmd[256];
    snprintf(timezone_cmd, sizeof(timezone_cmd), 
        "PRAGMA timezone_offset = '%s';", TIMEZONE_OFFSET);
    sqlite3_exec(db, timezone_cmd, NULL, NULL, NULL);

    if (sqlite3_prepare_v2(db, APPEND_SQL_CMD, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error preparing %s: %s\n", APPEND_SQL_CMD, sqlite3_errmsg(db)); 
        sqlite3_close(db);
        return -1;
    }

    sqlite3_bind_text(stmt, 1, value1, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, value2);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 0;
}

// query last value from the table
int dbase_query(const char *db_name) {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int last_value = -1;

    if (sqlite3_open(db_name, &db) != SQLITE_OK) {
        fprintf(stderr, "Error opening %s database\n", db_name);
        sqlite3_close(db);
        return -1;
    }

    // Set timezone
    char timezone_cmd[256];
    snprintf(timezone_cmd, sizeof(timezone_cmd), 
        "PRAGMA timezone_offset = '%s';", TIMEZONE_OFFSET);
    sqlite3_exec(db, timezone_cmd, NULL, NULL, NULL);

    if (sqlite3_prepare_v2(db, QUERY_SQL_CMD, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error preparing %s: %s\n", QUERY_SQL_CMD, sqlite3_errmsg(db)); 
        sqlite3_close(db);
        return -1;
    }

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *local_timestamp = (const char *)sqlite3_column_text(stmt, 0);
        if (local_timestamp) {
            printf("Data timestamp: %s\n", local_timestamp);
        } else {
            printf("No timestamp available\n");
        }
        last_value = sqlite3_column_int(stmt, 1);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return last_value;
}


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
        // printf("Here");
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