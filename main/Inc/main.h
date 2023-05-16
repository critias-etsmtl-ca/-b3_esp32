#include <stdio.h>
#include <string.h>
#include <sys/param.h>
#include <sys/fcntl.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_netif.h"

#include "nvs_flash.h"

#include "esp_timer.h"

#include "esp_http_client.h"
#include "sdkconfig.h"


#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_event.h" //Depreciated

#include "lwip/err.h"
#include "lwip/sockets.h"
#include "lwip/sys.h"
#include <lwip/netdb.h>
#include "lwip/dns.h"
//#include "addr_from_stdin.h"

#include "lsl_sample.h"
#include "lsl_info.h"
#include "lsl_discovery.h"
#include "lsl_synchronization.h"
#include "config.h"

/*----------- Librairies ADC ---------*/

#include "driver/adc.h"
#include "esp_adc_cal.h"
#include "driver/gpio.h"

#include "driver/gpio.h"
#include "driver/uart.h"
#include "sdkconfig.h"
#include "esp_log.h"

/*------------ RingBuffer -------------*/

//#include "freertos/ringbuf.h"
/*------------ Queue -------------*/

#include "freertos/queue.h"


#include "sinus_generator.h"

/*-----------  Config WIFI  ----------*/
#define _ESP_WIFI_SSID      "CritiasLSL2.4GHz"
#define _ESP_WIFI_PASS      ""
#define _ESP_MAXIMUM_RETRY  5

#define _WIFI_CONNECTED_BIT BIT0
#define _WIFI_FAIL_BIT      BIT1

#define _XML_FILE_SIZE 650




