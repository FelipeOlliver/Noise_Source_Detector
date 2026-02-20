#include "logger.h"
#include "metrics.h"
#include "benchmark_config.h"

#include <stdio.h>
#include <inttypes.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


/* ============================================================
 *  PRIVATE STATE
 * ============================================================ */

static TaskHandle_t s_logger_task = NULL;
static bool s_running = false;
static uint32_t s_interval_ms = MONITOR_INTERVAL_MS;


/* ============================================================
 *  LOG FORMATTERS
 * ============================================================ */

#if LOG_OUTPUT_JSON
static void logger_print_json(const system_metrics_t *m)
{
    printf(
        "{"
        "\"cpu\":%.2f,"
        "\"heap\":%" PRIu32 ","
        "\"block\":%" PRIu32 ","
        "\"fps\":%" PRIu32 ","
        "\"drops\":%" PRIu32 ","
        "\"audio_err\":%" PRIu32 ","
        "\"audio_rms\":%.2f,"
        "\"wifi_lat\":%" PRIu32 ","
        "\"wifi_loss\":%" PRIu32 ","
        "\"temp\":%.2f,"
        "\"uptime\":%" PRIu64
        "}\n",

        m->cpu_usage_percent,
        m->heap_free_bytes,
        m->largest_free_block_bytes,
        m->camera_fps,
        m->camera_frame_drops,
        m->audio_errors,
        m->audio_rms_level,
        m->wifi_latency_ms,
        m->wifi_packet_loss,
        m->temperature_c,
        m->uptime_ms
    );
}
#endif


#if LOG_OUTPUT_HUMAN_READ
static void logger_print_human(const system_metrics_t *m)
{
    printf(
        "[CPU: %.1f%%] "
        "[Heap: %" PRIu32 " B] "
        "[FPS: %" PRIu32 "] "
        "[AudioErr: %" PRIu32 "] "
        "[WiFi: %" PRIu32 " ms] "
        "[Temp: %.1f C] "
        "[Up: %" PRIu64 " ms]\n",

        m->cpu_usage_percent,
        m->heap_free_bytes,
        m->camera_fps,
        m->audio_errors,
        m->wifi_latency_ms,
        m->temperature_c,
        m->uptime_ms
    );
}
#endif


/* ============================================================
 *  LOGGER TASK
 * ============================================================ */

static void logger_task(void *arg)
{
    system_metrics_t snapshot;

    s_running = true;

    while (s_running) {

        metrics_get_snapshot(&snapshot);

#if LOG_OUTPUT_JSON
        logger_print_json(&snapshot);
#elif LOG_OUTPUT_HUMAN_READ
        logger_print_human(&snapshot);
#endif

        vTaskDelay(pdMS_TO_TICKS(s_interval_ms));
    }

    s_logger_task = NULL;
    vTaskDelete(NULL);
}


/* ============================================================
 *  PUBLIC API
 * ============================================================ */

void logger_init(void)
{
    s_logger_task = NULL;
    s_running = false;
}


void logger_start(void)
{
    if (s_logger_task != NULL)
        return;

    xTaskCreate(
        logger_task,
        "logger_task",
        TASK_STACK_LOGGER,
        NULL,
        TASK_PRIO_LOGGER,
        &s_logger_task
    );
}


void logger_stop(void)
{
    s_running = false;
}


bool logger_is_running(void)
{
    return s_running;
}


void logger_set_interval(uint32_t interval_ms)
{
    if (interval_ms > 0)
        s_interval_ms = interval_ms;
}