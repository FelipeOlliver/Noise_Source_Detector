idf_component_register(
    SRCS "event_pipeline.c" "event_pipeline_old.c"
    INCLUDE_DIRS "include"
    REQUIRES 
        log
        freertos
        audio_monitor
        event_manager
        http_uploader
        http_uploader_chunk
        sd_manager
)