                   
set(SOURCES
    Src/main.c
    Src/signal_generator.c
    Src/wifi_config.c
    Src/tasks.c
    Src/pull_request.c
    LabStreamingLayer/Src/lsl_discovery.c
    LabStreamingLayer/Src/lsl_info.c
    LabStreamingLayer/Src/lsl_sample.c
    LabStreamingLayer/Src/lsl_synchronization.c
)


set(INCLUDE_DIRS
    Inc
    LabStreamingLayer/Inc

)

idf_component_register(
    SRCS ${SOURCES}
    INCLUDE_DIRS ${INCLUDE_DIRS})