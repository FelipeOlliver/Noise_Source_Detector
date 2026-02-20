#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "metrics.h"
#include "monitor.h"
#include "logger.h"
#include "benchmark_config.h"
#include "camera_benchmark.h"


/* ============================================================
 *  SYSTEM BOOT BANNER
 * ============================================================ */

static void print_boot_banner(void)
{
    printf("\n");
    printf("========================================\n");
    printf("  ESP32-S3 Benchmark Firmware\n");
    printf("  Build: %s %s\n", __DATE__, __TIME__);
    printf("========================================\n");
    printf("\n");
}


/* ============================================================
 *  SYSTEM INITIALIZATION
 * ============================================================ */

static void system_init(void)
{
    printf("[BOOT] Initializing metrics...\n");
    metrics_init();

    printf("[BOOT] Initializing monitor...\n");
    monitor_init();

    printf("[BOOT] Initializing logger...\n");
    logger_init();

    printf("[BOOT] Initializing camera benchmark...\n");
    camera_benchmark_init();
}


/* ============================================================
 *  SYSTEM START
 * ============================================================ */

static void system_start(void)
{
    printf("[BOOT] Starting monitor...\n");
    monitor_start();

    printf("[BOOT] Starting logger...\n");
    logger_start();

    printf("[BOOT] System running.\n\n");
}


/* ============================================================
 *  MAIN ENTRY POINT
 * ============================================================ */

void app_main(void)
{
    print_boot_banner();

    system_init();
    system_start();

    /* --------------------------------------------------------
     * Main idle loop
     * --------------------------------------------------------
     * Keep lightweight. Future orchestration can go here.
     */

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}