idf_component_register(
    SRCS "monitor.c"
    INCLUDE_DIRS "include"
    REQUIRES metrics config freertos esp_timer heap
)