#include "event_pipeline.h"

#include <stdio.h>
#include <string.h>

#include "esp_log.h"
#include "esp_err.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "audio_monitor.h"
#include "event_manager.h"
#include "http_uploader.h"
#include "http_uploader_chunk.h"
#include "sd_manager.h"

#define TAG "EVENT_PIPELINE"
#define CHUNK_SIZE 4096

/* ================= STREAM CALLBACK ================= */

static esp_err_t s_write_err = ESP_OK;

static void sd_chunk_callback(const uint8_t *data, size_t len)
{
    if (s_write_err != ESP_OK) return;

    s_write_err = http_uploader_write(data, len);
}

/* ================= EVENT HANDLER ================= */

static void handle_event(void)
{
    //char event_id[64];
    char video_path[128];

    ESP_LOGI(TAG, "Generating event ID...");
    //event_manager_generate_id(event_id, sizeof(event_id));
    char event_id[64] = "Event_18_03_2026_13_45_22";
    ESP_LOGI(TAG, "Event ID: %s", event_id);

    if (event_manager_already_sent(event_id)) {
        ESP_LOGW(TAG, "Event already sent. Ignoring.");
        return;
    }

    ESP_LOGI(TAG, "Building video path...");
    event_manager_build_video_path(event_id, video_path, sizeof(video_path));
    ESP_LOGI(TAG, "Video path: %s", video_path);

    size_t file_size = sd_get_file_size(video_path);
    if (file_size == 0) {
        ESP_LOGE(TAG, "Video file not found or empty");
        return;
    }

    ESP_LOGI(TAG, "Video size: %u bytes", (unsigned)file_size);
    ESP_LOGI(TAG, "Starting upload...");

    char filename[80];
    snprintf(filename, sizeof(filename), "%s.mp4", event_id);

    /* ========= HTTP BEGIN ========= */
    esp_err_t err = http_uploader_begin(event_id, "video.mp4", file_size);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "http_uploader_begin failed");
        return;
    }

    /* ========= STREAM FILE ========= */
    s_write_err = ESP_OK;

    err = sd_stream_file(video_path, CHUNK_SIZE, sd_chunk_callback);
    if (err != ESP_OK || s_write_err != ESP_OK) {
        ESP_LOGE(TAG, "Streaming failed");
        http_uploader_end();
        return;
    }

    /* ========= HTTP END ========= */
    err = http_uploader_end();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "http_uploader_end failed");
        return;
    }

    ESP_LOGI(TAG, "Upload complete!");
    event_manager_mark_sent(event_id);
}

/* ================= PIPELINE LOOP ================= */

void event_pipeline_start(void)
{
    ESP_LOGI(TAG, "Event pipeline started");
    ESP_LOGI(TAG, "System in STANDBY. Waiting audio trigger...");

    while (1) {
        if (audio_event_detected()) {
            ESP_LOGW(TAG, "AUDIO EVENT DETECTED!");
            handle_event();
            ESP_LOGI(TAG, "Returning to STANDBY...");
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}