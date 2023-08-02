#include <stdio.h>
#include <string.h>

#include "esp_log.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_event.h"

#include "lwip/ip_addr.h"

#include "freertos/event_groups.h"




/*-----------  Config WIFI  ----------*/
#define _ESP_WIFI_SSID      "CritiasLSL2.4GHz"
#define _ESP_WIFI_PASS      ""
#define _ESP_MAXIMUM_RETRY  5

#define _WIFI_CONNECTED_BIT BIT0
#define _WIFI_FAIL_BIT      BIT1

#define _XML_FILE_SIZE 650


void test(void);

static void event_handler(void* arg, esp_event_base_t event_base,int32_t event_id, void* event_data);
void wifi_init_sta(void);

char* get_ip(void);
