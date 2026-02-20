#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void camera_benchmark_init(void);
void camera_benchmark_start(void);
void camera_benchmark_stop(void);
bool camera_benchmark_is_running(void);

#ifdef __cplusplus
}
#endif