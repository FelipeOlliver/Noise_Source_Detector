#include "monitor.h"
#include "metrics.h"
#include "benchmark_config.h"

#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "esp_system.h"


/* ============================================================
 *  PRIVATE STATE
 * ============================================================ */

static TaskHandle_t s_monitor_task = NULL;
static bool s_running = false;


/* ============================================================
 *  CPU USAGE CALCULATION
 * ============================================================ */

static float monitor_calculate_cpu_usage(void)
{
#if configGENERATE_RUN_TIME_STATS

    char stats_buffer[512];
    memset(stats_buffer, 0, sizeof(stats_buffer));

    vTaskGetRunTimeStats(stats_buffer);

    /*
     * Parsing runtime stats text is expensive and ugly.
     * For benchmark firmware, we use a simplified estimation:
     *
     * If idle task usage is known → CPU = 100 - idle%
     */

    TaskStatus_t task_status[16];
    uint32_t total_runtime = 0;

    UBaseType_t task_count = uxTaskGetSystemState(
        task_status,
        16,
        &total_runtime
    );

    if (task_count == 0 || total_runtime == 0)
        return 0.0f;

    uint32_t idle_runtime = 0;

    for (UBaseType_t i = 0; i < task_count; i++) {
        if (strstr(task_status[i].pcTaskName, "IDLE")) {
            idle_runtime = task_status[i].ulRunTimeCounter;
            break;
        }
    }

    float idle_percent =
        (100.0f * idle_runtime) / (float)total_runtime;

    return 100.0f - idle_percent;

#else
    return 0.0f;
#endif
}


/* ============================================================
 *  MEMORY MONITORING
 * ============================================================ */

static void monitor_memory(void)
{
    uint32_t heap_free =
        heap_caps_get_free_size(MALLOC_CAP_DEFAULT);

    uint32_t largest_block =
        heap_caps_get_largest_free_block(MALLOC_CAP_DEFAULT);

    metrics_update_memory(heap_free, largest_block);
}


/* ============================================================
 *  UPTIME
 * ============================================================ */

static void monitor_uptime(void)
{
    uint64_t uptime_ms =
        esp_timer_get_time() / 1000ULL;

    metrics_update_uptime(uptime_ms);
}


/* ============================================================
 *  MAIN MONITOR TASK
 * ============================================================ */

static void monitor_task(void *arg)
{
    s_running = true;

    while (s_running) {

        /* CPU */
        float cpu = monitor_calculate_cpu_usage();
        metrics_update_cpu(cpu);

        /* Memory */
        monitor_memory();

        /* Uptime */
        monitor_uptime();

        /* TODO: temperature (if sensor available) */

        vTaskDelay(pdMS_TO_TICKS(MONITOR_INTERVAL_MS));
    }

    vTaskDelete(NULL);
}


/* ============================================================
 *  PUBLIC API
 * ============================================================ */

void monitor_init(void)
{
    s_monitor_task = NULL;
    s_running = false;
}


void monitor_start(void)
{
    if (s_monitor_task != NULL)
        return;

    xTaskCreate(
        monitor_task,
        "monitor_task",
        TASK_STACK_MONITOR,
        NULL,
        TASK_PRIO_MONITOR,
        &s_monitor_task
    );
}


void monitor_stop(void)
{
    s_running = false;
    s_monitor_task = NULL;
}


bool monitor_is_running(void)
{
    return s_running;
}