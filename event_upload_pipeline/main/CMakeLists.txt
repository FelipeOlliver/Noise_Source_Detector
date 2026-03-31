idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    REQUIRES event_manager event_pipeline wifi_manager sd_manager http_uploader http_uploader_chunk
)