#include "event_manager.h"

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#include "esp_log.h"

#define TAG "EVENT_MANAGER"
#define SD_BASE_PATH "/sdcard"
#define VIDEO_EXT ".mp4"
#define SENT_DB_PATH "/sdcard/.sent_events"

void event_manager_init(void)
{
    ESP_LOGI(TAG, "Event manager initialized");
}

/* ================= TIMESTAMP ================= */

void event_manager_generate_id(char *out, int max_len)
{
    time_t now;
    struct tm timeinfo;

    time(&now);
    localtime_r(&now, &timeinfo);

    snprintf(out, max_len,
             "Event_%02d_%02d_%04d_%02d_%02d_%02d",
             timeinfo.tm_mday,
             timeinfo.tm_mon + 1,
             timeinfo.tm_year + 1900,
             timeinfo.tm_hour,
             timeinfo.tm_min,
             timeinfo.tm_sec);
}

/* ================= PATH ================= */

void event_manager_build_video_path(const char *event_id,
                                    char *out_path,
                                    int max_len)
{
    snprintf(out_path, max_len,
             "%s/%s%s",
             SD_BASE_PATH,
             event_id,
             VIDEO_EXT);
}

/* ================= DUPLICATE CHECK ================= */

static bool file_exists(const char *path)
{
    struct stat st;
    return stat(path, &st) == 0;
}

bool event_manager_already_sent(const char *event_id)
{
    FILE *f = fopen(SENT_DB_PATH, "r");
    if (!f) return false;

    char line[128];

    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (strcmp(line, event_id) == 0) {
            fclose(f);
            return true;
        }
    }

    fclose(f);
    return false;
}

void event_manager_mark_sent(const char *event_id)
{
    FILE *f = fopen(SENT_DB_PATH, "a");
    if (!f) {
        ESP_LOGE(TAG, "Failed to open sent DB");
        return;
    }

    fprintf(f, "%s\n", event_id);
    fclose(f);

    ESP_LOGI(TAG, "Event marked as sent: %s", event_id);
}