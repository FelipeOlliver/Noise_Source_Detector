#include "esp_log.h"

#include "wifi_manager.h"
#include "sd_manager.h"
#include "event_manager.h"
#include "event_pipeline.h"

static const char *TAG = "MAIN";

void app_main(void)
{
    ESP_LOGI(TAG, "System booting...");

    wifi_manager_init();

    ESP_LOGI(TAG, "Mounting SD...");
    if (sd_manager_init() != ESP_OK) {
        ESP_LOGE(TAG, "SD mount failed");
        return;
    }

    event_manager_init();

    ESP_LOGI(TAG, "Starting event pipeline...");
    event_pipeline_start();
}