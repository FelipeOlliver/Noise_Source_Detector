#pragma once

/*
 * ============================================================
 *  BENCHMARK FIRMWARE CONFIGURATION
 *  Project: Motorcycle Noise Detector - ESP32-S3 Benchmark
 * ============================================================
 *
 *  This file centralizes all configurable parameters for the
 *  platform benchmark firmware.
 *
 *  Modify here to switch test modes and system limits.
 *
 */


/* ============================================================
 *  1. GLOBAL MODULE ENABLE FLAGS
 * ============================================================ */

#define ENABLE_MONITOR          1
#define ENABLE_LOGGER           1
#define ENABLE_WIFI             1
#define ENABLE_CAMERA           1
#define ENABLE_AUDIO            1


/* ============================================================
 *  2. BENCHMARK MODES
 * ============================================================ */

#define MODE_CPU_ONLY           0
#define MODE_CAMERA_ONLY        0
#define MODE_AUDIO_ONLY         0
#define MODE_WIFI_ONLY          0
#define MODE_FULL_STRESS        1   // Recommended for final validation


/* ============================================================
 *  3. TASK CONFIGURATION
 * ============================================================ */

#define TASK_STACK_MONITOR      4096
#define TASK_STACK_LOGGER       4096
#define TASK_STACK_WIFI         6144
#define TASK_STACK_CAMERA       12288
#define TASK_STACK_AUDIO        8192

#define TASK_PRIO_MONITOR       5
#define TASK_PRIO_CAMERA        4
#define TASK_PRIO_AUDIO         4
#define TASK_PRIO_WIFI          3
#define TASK_PRIO_LOGGER        2


/* ============================================================
 *  4. MONITOR CONFIGURATION
 * ============================================================ */

#define MONITOR_INTERVAL_MS     1000
#define STRESS_TEST_DURATION_H  6      // 0 = infinite


/* ============================================================
 *  5. CAMERA BENCHMARK CONFIGURATION
 * ============================================================ */

// Supported examples: FRAMESIZE_QVGA, FRAMESIZE_VGA
#define CAMERA_FRAME_SIZE       FRAMESIZE_VGA

#define CAMERA_PIXEL_FORMAT     PIXFORMAT_JPEG
#define CAMERA_JPEG_QUALITY     12      // Lower = better quality
#define CAMERA_FB_COUNT         2

#define CAMERA_TARGET_FPS       15


/* ============================================================
 *  6. AUDIO BENCHMARK CONFIGURATION
 * ============================================================ */

#define AUDIO_SAMPLE_RATE       16000   // 16000 / 22050 / 44100
#define AUDIO_BITS_PER_SAMPLE   16
#define AUDIO_BUFFER_SAMPLES    1024

#define AUDIO_CHANNEL_FORMAT    I2S_CHANNEL_FMT_ONLY_LEFT

#define AUDIO_MAX_ALLOWED_ERRORS    0


/* ============================================================
 *  7. WIFI BENCHMARK CONFIGURATION
 * ============================================================ */

#define WIFI_SSID               "YOUR_SSID"
#define WIFI_PASSWORD           "YOUR_PASSWORD"

#define WIFI_TEST_SERVER_IP     "192.168.0.100"
#define WIFI_TEST_SERVER_PORT   5000

#define WIFI_TEST_PACKET_SIZE   1024    // bytes
#define WIFI_TEST_INTERVAL_MS   1000

#define WIFI_MAX_ALLOWED_LATENCY_MS   200


/* ============================================================
 *  8. SYSTEM LIMITS (GO / NO-GO CRITERIA)
 * ============================================================ */

#define MAX_ALLOWED_CPU_USAGE           80.0f
#define MIN_ALLOWED_FREE_HEAP_BYTES     (20 * 1024)
#define MAX_ALLOWED_TEMPERATURE_C       75
#define MIN_ALLOWED_FPS                 10


/* ============================================================
 *  9. DEBUG & LOGGING OPTIONS
 * ============================================================ */

#define LOG_OUTPUT_JSON          1
#define LOG_OUTPUT_HUMAN_READ    0

#define ENABLE_VERBOSE_ERRORS    1


/* ============================================================
 *  10. WATCHDOG CONFIGURATION
 * ============================================================ */

#define ENABLE_WATCHDOG          1
#define WATCHDOG_TIMEOUT_SEC     10


/* ============================================================
 *  11. SAFETY VALIDATIONS
 * ============================================================ */

#if MODE_FULL_STRESS
    #undef ENABLE_CAMERA
    #undef ENABLE_AUDIO
    #undef ENABLE_WIFI
    #define ENABLE_CAMERA 1
    #define ENABLE_AUDIO  1
    #define ENABLE_WIFI   1
#endif
