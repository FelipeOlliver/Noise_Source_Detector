#pragma once
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t http_uploader_begin(const char *event_id,
                              const char *filename,
                              size_t content_length);

esp_err_t http_uploader_write(const uint8_t *data, size_t len);

esp_err_t http_uploader_end(void);

#ifdef __cplusplus
}
#endif