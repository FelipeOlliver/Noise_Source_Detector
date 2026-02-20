#pragma once

/*
 * ============================================================
 *  SYSTEM MONITOR INTERFACE
 *  Project: ESP32-S3 Benchmark Firmware
 * ============================================================
 *
 *  The monitor component is responsible for collecting
 *  system performance metrics and feeding the metrics module.
 *
 *  Responsibilities:
 *  - CPU usage measurement
 *  - Memory monitoring
 *  - Uptime tracking
 *  - Temperature measurement (if supported)
 *
 */

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif


/* ============================================================
 *  1. PUBLIC API
 * ============================================================ */

/**
 * @brief Initialize the monitor subsystem
 *
 * Must be called once before monitor_start().
 */
void monitor_init(void);


/**
 * @brief Start the monitoring task
 *
 * Creates and starts the background monitoring task.
 */
void monitor_start(void);


/**
 * @brief Stop the monitoring task
 *
 * Safely stops the monitor task.
 */
void monitor_stop(void);


/**
 * @brief Check if monitor is running
 *
 * @return true if running, false otherwise
 */
bool monitor_is_running(void);


#ifdef __cplusplus
}
#endif