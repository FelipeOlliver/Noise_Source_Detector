#pragma once
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t http_uploader_send_file(const char *filepath,
                                  const char *event_id);

#ifdef __cplusplus
}
#endif