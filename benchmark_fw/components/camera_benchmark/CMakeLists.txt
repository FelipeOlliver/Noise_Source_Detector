idf_component_register(
    SRCS
        "camera_benchmark.c"

    INCLUDE_DIRS
        "include"

    REQUIRES
        esp32-camera
        metrics
        config
        freertos
        esp_timer
)