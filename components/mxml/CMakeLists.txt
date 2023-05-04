#idf_component_register(SRCS "main_wifi.c" "lsl_synchronization.c" "lsl_discovery.c" "lsl_sample.c" "lsl_info.c"
#                    INCLUDE_DIRS ".")
#set(COMPONENT_SRC "main_wifi.c"  )
set(COMPONENT_SRCDIRS ".")

set(COMPONENT_ADD_INCLUDEDIRS ".")

#set(COMPONENT_ADD_INCLUDEDIRS "../include")

#include "lsl_sample.h"
#include "lsl_info.h"
#include "lsl_discovery.h"
#include "lsl_synchronization.h"
#include "config.h"

# set(EXTRA_COMPONENT_DIRS "../src" "../include" "../bin")
register_component()