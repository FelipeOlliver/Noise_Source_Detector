#include "event_pipeline.h"

#include <stdio.h>
#include <string.h>

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "audio_monitor.h"
#include "event_manager.h"
#include "http_uploader_chunk.h"
#include "sd_manager.h"

#define TAG "EVENT_PIPELINE"

// 🔧 SIMULAÇÃO: ID fixo (igual ao arquivo no SD)
#define SIMULATED_EVENT_ID "Event_18_03_2026_13_45_22"

static void handle_event(void)
{
    ESP_LOGW(TAG, "AUDIO EVENT DETECTED!");

    // =============================
    // 1. Definir event_id (simulado)
    // =============================
    char event_id[64];
    snprintf(event_id, sizeof(event_id), "%s", SIMULATED_EVENT_ID);

    ESP_LOGI(TAG, "Event ID: %s", event_id);

    // =============================
    // 2. Verificar se já foi enviado
    // =============================
    if (event_manager_already_sent(event_id)) {
        ESP_LOGW(TAG, "Evento já enviado, ignorando...");
        return;
    }

    // =============================
    // 3. Montar caminho do vídeo
    // =============================
    char video_path[128];
    snprintf(video_path, sizeof(video_path),
             "/sdcard/%s.mp4", event_id);

    ESP_LOGI(TAG, "Video path: %s", video_path);

    // =============================
    // 4. Validar arquivo
    // =============================
    size_t size = sd_get_file_size(video_path);

    if (size == 0) {
        ESP_LOGE(TAG, "Video file not found or empty");
        return;
    }

    ESP_LOGI(TAG, "Video size: %d bytes", (int)size);

    // =============================
    // 5. Enviar via HTTP (chunks)
    // =============================
    ESP_LOGI(TAG, "Starting chunk upload...");

    esp_err_t err = http_uploader_send_file(video_path, event_id);

    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Upload failed");
        return;
    }

    // =============================
    // 6. Marcar como enviado
    // =============================
    event_manager_mark_sent(event_id);

    ESP_LOGI(TAG, "Evento enviado com sucesso!");
}

void event_pipeline_start(void)
{
    ESP_LOGI(TAG, "Event pipeline started");
    ESP_LOGI(TAG, "System in STANDBY. Waiting audio trigger...");

    audio_monitor_init();

    while (1) {

        if (audio_event_detected()) {

            handle_event();

            ESP_LOGI(TAG, "Returning to STANDBY...");
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}