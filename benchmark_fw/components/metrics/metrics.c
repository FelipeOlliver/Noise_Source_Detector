#include "metrics.h"

#include <string.h>
#include "esp_timer.h"


/* ============================================================
 *  PRIVATE STATE
 * ============================================================ */

static system_metrics_t s_metrics;
static SemaphoreHandle_t s_metrics_mutex = NULL;


/* ============================================================
 *  INTERNAL HELPERS
 * ============================================================ */

static inline void metrics_lock(void)
{
    if (s_metrics_mutex) {
        xSemaphoreTake(s_metrics_mutex, portMAX_DELAY);
    }
}

static inline void metrics_unlock(void)
{
    if (s_metrics_mutex) {
        xSemaphoreGive(s_metrics_mutex);
    }
}


/* ============================================================
 *  INITIALIZATION
 * ============================================================ */

void metrics_init(void)
{
    memset(&s_metrics, 0, sizeof(system_metrics_t));

    if (s_metrics_mutex == NULL) {
        s_metrics_mutex = xSemaphoreCreateMutex();
    }

    /* Initialize uptime reference */
    s_metrics.uptime_ms = esp_timer_get_time() / 1000ULL;
}


/* ============================================================
 *  UPDATE FUNCTIONS
 * ============================================================ */

void metrics_update_cpu(float cpu_percent)
{
    metrics_lock();
    s_metrics.cpu_usage_percent = cpu_percent;
    metrics_unlock();
}


void metrics_update_memory(uint32_t heap_free,
                           uint32_t largest_block)
{
    metrics_lock();
    s_metrics.heap_free_bytes = heap_free;
    s_metrics.largest_free_block_bytes = largest_block;
    metrics_unlock();
}


void metrics_update_camera(uint32_t fps,
                           uint32_t frame_drops)
{
    metrics_lock();
    s_metrics.camera_fps = fps;
    s_metrics.camera_frame_drops = frame_drops;
    metrics_unlock();
}


void metrics_update_audio(uint32_t errors,
                          float rms)
{
    metrics_lock();
    s_metrics.audio_errors = errors;
    s_metrics.audio_rms_level = rms;
    metrics_unlock();
}


void metrics_update_wifi(uint32_t latency_ms,
                         uint32_t packet_loss)
{
    metrics_lock();
    s_metrics.wifi_latency_ms = latency_ms;
    s_metrics.wifi_packet_loss = packet_loss;
    metrics_unlock();
}


void metrics_update_temperature(float temp_c)
{
    metrics_lock();
    s_metrics.temperature_c = temp_c;
    metrics_unlock();
}


void metrics_update_uptime(uint64_t uptime_ms)
{
    metrics_lock();
    s_metrics.uptime_ms = uptime_ms;
    metrics_unlock();
}


/* ============================================================
 *  SNAPSHOT ACCESS
 * ============================================================ */

void metrics_get_snapshot(system_metrics_t *out_metrics)
{
    if (!out_metrics) {
        return;
    }

    metrics_lock();
    memcpy(out_metrics, &s_metrics, sizeof(system_metrics_t));
    metrics_unlock();
}


/* ============================================================
 *  RESET
 * ============================================================ */

void metrics_reset(void)
{
    metrics_lock();
    memset(&s_metrics, 0, sizeof(system_metrics_t));
    metrics_unlock();
}