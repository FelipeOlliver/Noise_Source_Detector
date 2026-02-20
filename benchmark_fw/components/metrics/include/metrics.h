#pragma once

/*
 * ============================================================
 *  SYSTEM METRICS INTERFACE
 *  Project: ESP32-S3 Benchmark Firmware
 * ============================================================
 *
 *  Thread-safe system metrics collection interface.
 *
 *  All tasks must update metrics using this API.
 *  Direct access to internal structures is forbidden.
 *
 */

#include <stdint.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#ifdef __cplusplus
extern "C" {
#endif


/* ============================================================
 *  1. SYSTEM METRICS STRUCTURE
 * ============================================================ */

typedef struct
{
    /* ---------- CPU ---------- */
    float cpu_usage_percent;

    /* ---------- Memory ---------- */
    uint32_t heap_free_bytes;
    uint32_t largest_free_block_bytes;

    /* ---------- Camera ---------- */
    uint32_t camera_fps;
    uint32_t camera_frame_drops;

    /* ---------- Audio ---------- */
    uint32_t audio_errors;
    float audio_rms_level;

    /* ---------- WiFi ---------- */
    uint32_t wifi_latency_ms;
    uint32_t wifi_packet_loss;

    /* ---------- System ---------- */
    float temperature_c;
    uint64_t uptime_ms;

} system_metrics_t;


/* ============================================================
 *  2. INITIALIZATION
 * ============================================================ */

/**
 * @brief Initialize metrics subsystem
 *
 * Must be called once at boot before tasks start.
 */
void metrics_init(void);


/* ============================================================
 *  3. UPDATE FUNCTIONS (THREAD-SAFE)
 * ============================================================ */

/* CPU */
void metrics_update_cpu(float cpu_percent);

/* Memory */
void metrics_update_memory(uint32_t heap_free,
                           uint32_t largest_block);

/* Camera */
void metrics_update_camera(uint32_t fps,
                           uint32_t frame_drops);

/* Audio */
void metrics_update_audio(uint32_t errors,
                          float rms);

/* WiFi */
void metrics_update_wifi(uint32_t latency_ms,
                         uint32_t packet_loss);

/* Temperature */
void metrics_update_temperature(float temp_c);

/* Uptime */
void metrics_update_uptime(uint64_t uptime_ms);


/* ============================================================
 *  4. SNAPSHOT ACCESS
 * ============================================================ */

/**
 * @brief Get a consistent snapshot of system metrics
 *
 * Thread-safe copy of all metrics.
 *
 * @param out_metrics Pointer to output struct
 */
void metrics_get_snapshot(system_metrics_t *out_metrics);


/* ============================================================
 *  5. RESET FUNCTIONS
 * ============================================================ */

/**
 * @brief Reset all metrics to zero
 */
void metrics_reset(void);


#ifdef __cplusplus
}
#endif