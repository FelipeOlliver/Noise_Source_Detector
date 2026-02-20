#pragma once

/*
 * ============================================================
 *  SYSTEM LOGGER INTERFACE
 *  Project: ESP32-S3 Benchmark Firmware
 * ============================================================
 *
 *  The logger component is responsible for periodically
 *  reading system metrics and printing formatted output.
 *
 *  Responsibilities:
 *  - Snapshot system metrics
 *  - Format output (JSON / human-readable)
 *  - Print to UART
 *
 *  The logger does NOT calculate metrics.
 *
 */

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* ============================================================
 *  1. PUBLIC API
 * ============================================================ */

/**
 * @brief Initialize logger subsystem
 *
 * Must be called before logger_start().
 */
void logger_init(void);


/**
 * @brief Start logger task
 *
 * Creates and starts periodic logging task.
 */
void logger_start(void);


/**
 * @brief Stop logger task
 *
 * Stops periodic logging safely.
 */
void logger_stop(void);


/**
 * @brief Check if logger is running
 *
 * @return true if running, false otherwise
 */
bool logger_is_running(void);


/**
 * @brief Set logging interval
 *
 * @param interval_ms Interval in milliseconds
 */
void logger_set_interval(uint32_t interval_ms);


#ifdef __cplusplus
}
#endif