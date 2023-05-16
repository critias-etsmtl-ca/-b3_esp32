#ifndef __LSL_SYNCHRO_H__
#define __LSL_SYNCHRO_H__

#include "esp_system.h"
#include "esp_log.h"
#include "esp_timer.h"

#include <stdlib.h>
#include <string.h>

bool timedata_responder(char *rx_buffer, char *tx_buffer, double timestamp);

#endif //__LSL_SYNCHRO_H__
