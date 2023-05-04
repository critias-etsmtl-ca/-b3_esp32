#ifndef __CONFIG_H__
#define __CONFIG_H__


#include "endian.h"
//#include "driver/i2s.h"
//#include "freertos/queue.h"
#include "freertos/FreeRTOS.h"
#include "freertos/ringbuf.h"
#include "freertos/queue.h"

/*-----------  Config WIFI  ----------*/
#define WIFI_SSID "LAPTOP-THIBAUT"
#define WIFI_PASSWORD "12345678" 
#define CONFIG_IPV4 //on utilise IP version 4 et non version 6 (IPV6)
/* -----------------------------------*/

/*-----------  Config I2S  ----------*/
#define I2S_NUM 0 //I2S_NUM_0
#define I2S_RATE 44100
#define I2S_NB_BITS 16
#define I2S_NB_CHANNEL 0 //I2S_CHANNEL_FMT_RIGHT_LEFT 

/*-----------------------------------*/

/*-----------------------------------*/
typedef struct {
	RingbufHandle_t buf_handle;
	QueueSetHandle_t queue_set;
	//xQueueSetMemberHandle member;
	
}RingBufferParam_t;
/*-----------------------------------*/


/*-----------  Config LSL  ----------*/

/*LSL Connectivity*/
#define LSL_DATA_PORT 16572 //TCP port for sample transmission
#define LSL_SERVICE_PORT 16573 //UDP port for time synchronization
#define LSL_DISCOVERY_PORT 16571 //UDP port for discovery 

/*LSL info*/
#define LSL_NAME "CochlEEG"
#define LSL_TYPE "audio"
#define	LSL_SOURCE "mic"
#define	LSL_SESSION "default"
#define	LSL_HOSTNAME "ESP32"
#define	LSL_UID "test"
#define LSL_RATE I2S_RATE
#define LSL_DATA_SIZE I2S_NB_BITS/8
#define LSL_NB_CHANNEL 2
//LSL streamfeed
#define LSL_VERSION "110"
#define LSL_BYTE_ORDER BYTE_ORDER //ESP32 use little endian
#define LSL_SUPPRESS_SUBNORMALS "0"

/*LSL CHANNEL INFO*/
#define LSL_CHANNEL_LABEL_1 "MOE"
#define LSL_CHANNEL_TYPE_1 "audio"
#define LSL_CHANNEL_UNIT_1 "mv"

#define LSL_CHANNEL_LABEL_2 "MIE"
#define LSL_CHANNEL_TYPE_2 "audio"
#define LSL_CHANNEL_UNIT_2 "mv"


/* Ring buffer */
#define RINGBUF_SIZE 1000

/*-----------------------------------*/


#endif //__CONFIG_H__
