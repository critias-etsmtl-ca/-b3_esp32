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
#include <spi_flash_mmap.h>
#include <lwip/err.h>
#include <lwip/sys.h>
#include <lwip/netdb.h>
#include <lwip/sockets.h>

#define _PORT 1234
#define _SAMPLE_RATE 172
#define _SIGNAL_FREQ 1000
#define _BUFFER_SIZE 512


void generate_signal(float *buffer, int length, float freq,int sock);
void generate_eeg_signal(float *buffer, int length, float freq, float amplitude, float offset);
void send_signal(int sock, struct sockaddr *addr, socklen_t addrlen, float *buffer, int length);

