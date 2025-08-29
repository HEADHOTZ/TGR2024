#include "db_helper.h"
#include "project_app.h"

char status_sound;

// Define timezone offset (you might want to make this configurable)
#define TIMEZONE_OFFSET "+07:00"  // Adjust this to your timezone, e.g., "+07:00" for UTC+7

const char INIT_SQL_CMD[] = "CREATE TABLE IF NOT EXISTS data_table (\
    _id INTEGER PRIMARY KEY AUTOINCREMENT, \
    timestamp DATETIME DEFAULT (datetime('now', 'localtime')), \
    value1 TEXT \
)";

const char APPEND_SQL_CMD[] = "INSERT INTO data_table (value1, timestamp) \
    VALUES (?, datetime('now', 'localtime'))";

// Modified query to explicitly convert UTC to local time
const char QUERY_SQL_CMD[] = "SELECT datetime(timestamp, '" TIMEZONE_OFFSET "') AS local_timestamp, \
    value1 FROM data_table ORDER BY timestamp DESC LIMIT 1";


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

int dbase_append(const char *db_name, const char *value1) {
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

//This function is received memory from rasberry Pi

//Main Function Task
void *db_thr_fcn(void *ptr)
{
    while(1)
    {   
        //Multi threads wait for data from MQTT
        pthread_mutex_lock(&status_cond_mutex); 
        pthread_cond_wait(&status_cond, &status_cond_mutex);
        const char *db_name_mqtt = "/home/yo/Integration_project/main_Integrate/test_integrated_mqtt.db";
        dbase_init(db_name_mqtt);
        dbase_append(db_name_mqtt, status_shared);    
        printf("%s\n", status_shared);
        pthread_mutex_unlock(&status_cond_mutex);

        pthread_mutex_lock(&status_sound_cond_mutex); 
        pthread_cond_wait(&status_sound_cond, &status_sound_cond_mutex);
        const char *db_name_sound = "/home/yo/Integration_project/main_Integrate/test_integrated_sound.db";
        dbase_init(db_name_sound);
        dbase_append(db_name_sound, status_sound_shared);    
        printf("%s\n", status_sound_shared);
        pthread_mutex_unlock(&status_sound_cond_mutex);
    }
}