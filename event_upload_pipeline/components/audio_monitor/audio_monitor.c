#include "audio_monitor.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "AUDIO";
static bool triggered = false;

void audio_monitor_init(void)
{
    ESP_LOGI(TAG, "Audio monitor started (simulation)");
}

bool audio_event_detected(void)
{
    if (triggered) return false;

    ESP_LOGI(TAG, "Monitoring microphone...");
    vTaskDelay(pdMS_TO_TICKS(10000)); // espera 10s

    ESP_LOGI(TAG, "Sound level HIGH — EVENT TRIGGERED");
    triggered = true;
    return true;
}