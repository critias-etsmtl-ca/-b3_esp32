#include <math.h>
#include <stdio.h>
#include <string.h>


#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_wifi.h>
#include <esp_event.h>
#include <esp_log.h>
#include <esp_system.h>
#include <esp_netif.h>
//#include <spi_flash_mmap.h>
#include <lwip/err.h>
#include <lwip/sys.h>
#include <lwip/netdb.h>
#include <lwip/sockets.h>

#include	"lsl_config.h"

#define _SAMPLE_RATE 44100



int16_t sinus_16bits(long unsigned int i_sin,uint32_t frequency);
int16_t cosinus_16bits(long unsigned int i_sin,uint32_t frequency);
int16_t ramp_16bits(long unsigned int i,uint32_t frequency);

