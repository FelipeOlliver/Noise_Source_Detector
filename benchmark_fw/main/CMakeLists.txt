idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    REQUIRES
        metrics
        monitor
        logger
        config
        camera_benchmark
)
