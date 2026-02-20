#include "camera_benchmark.h"
#include "benchmark_config.h"

#include "esp_camera.h"
#include "esp_log.h"

static const char *TAG = "CAM_BENCH";

/* ============================================================
 *  CAMERA CONFIG (KIIRA 2)
 * ============================================================ */

static camera_config_t camera_config = {
    .pin_pwdn  = -1,
    .pin_reset = -1,

    .pin_xclk = 15,
    .pin_sccb_sda = 4,
    .pin_sccb_scl = 5,

    .pin_d7 = 16,
    .pin_d6 = 17,
    .pin_d5 = 18,
    .pin_d4 = 12,
    .pin_d3 = 10,
    .pin_d2 = 8,
    .pin_d1 = 9,
    .pin_d0 = 11,

    .pin_vsync = 6,
    .pin_href  = 7,
    .pin_pclk  = 13,

    .xclk_freq_hz = 20000000,
    .ledc_timer   = LEDC_TIMER_0,
    .ledc_channel = LEDC_CHANNEL_0,

    .pixel_format = PIXFORMAT_JPEG,

    .frame_size   = FRAMESIZE_QVGA,
    .jpeg_quality = 12,
    .fb_count     = 1,

    .grab_mode = CAMERA_GRAB_WHEN_EMPTY
};


/* ============================================================
 *  PUBLIC API
 * ============================================================ */

void camera_benchmark_init(void)
{
    ESP_LOGI(TAG, "Initializing camera...");

    esp_err_t err = esp_camera_init(&camera_config);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Camera init failed! Error: 0x%x", err);
        return;
    }

    sensor_t *s = esp_camera_sensor_get();
    if (s == NULL) {
        ESP_LOGE(TAG, "Sensor not detected!");
        return;
    }

    ESP_LOGI(TAG, "Camera initialized successfully");
    ESP_LOGI(TAG, "Sensor PID: 0x%02X", s->id.PID);
}

void camera_benchmark_start(void)
{
    // Etapa 1: não implementado ainda
}

void camera_benchmark_stop(void)
{
    // Etapa 1: não implementado ainda
}

bool camera_benchmark_is_running(void)
{
    return false;
}