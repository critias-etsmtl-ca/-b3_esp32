#pragma once


#include <stdio.h>
#include <string.h>

#include "esp_log.h"
#include "esp_timer.h"

#include "lwip/err.h"
#include "lwip/sockets.h"
#include "lwip/sys.h"
#include "lwip/netdb.h"
#include "lwip/dns.h"

#include "lsl_config.h"
#include "lsl_synchronization.h"
#include "lsl_discovery.h"

#include "signal_generator.h"

#include "driver/uart.h"

#include "pull_request.h"


#define RX_BUF_SIZE  2800

#define _XML_FILE_SIZE 650


void time_sync_task(void *pvParam);
void udp_server_task(void *pvParameters);
void stream_data_task(void * data);
void handel_socket_task(void *data);
void tcp_server_task(void *pvParam);
void rx_task(void *arg);

