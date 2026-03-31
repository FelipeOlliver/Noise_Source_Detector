#pragma once

#include "esp_err.h"
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


esp_err_t sd_manager_init(void);

void sd_manager_list_files(const char *path);

typedef void (*sd_chunk_callback_t)(const uint8_t *data, size_t len);

esp_err_t sd_stream_file(const char *path,
                         size_t chunk_size,
                         sd_chunk_callback_t callback);

size_t sd_get_file_size(const char *path);

#ifdef __cplusplus
}
#endif