#ifndef __CONFIG_H__
#define __CONFIG_H__

#include "string.h"
#include "endian.h"
#include "freertos/FreeRTOS.h"
#include "freertos/ringbuf.h"
#include "freertos/queue.h"


#define CONFIG_IPV4 //on utilise IP version 4 et non version 6 (IPV6)


/*-----------------------------------*/
typedef struct {
	RingbufHandle_t buf_handle;
	QueueSetHandle_t queue_set;
	
}RingBufferParam_t;
/*-----------------------------------*/


/*-----------  Config LSL  ----------*/

/*LSL Connectivity*/
#define LSL_DATA_PORT 16572 //TCP port for sample transmission
#define LSL_SERVICE_PORT 16573 //UDP port for time synchronization


#define LSL_DISCOVERY_PORT 16571 //UDP port for discovery 

#define	ESP_NUM	"_1"
/*******LSL info*********/
#define LSL_NAME "B3"
#define LSL_TYPE "audio"
#define	LSL_SOURCE "mic"
#define	LSL_SESSION "default"
#define	LSL_HOSTNAME "ESP32"
#define	LSL_UID "test"
#define LSL_RATE 44100
#define LSL_DATA_SIZE 2
#define LSL_NB_CHANNEL 7


/****************LSL streamfeed******************/
#define LSL_VERSION "1.10"
#define LSL_BYTE_ORDER BYTE_ORDER //ESP32 use little endian
#define LSL_SUPPRESS_SUBNORMALS "0"



/******LSL CHANNEL INFO********/
#define LSL_CHANNEL_LABEL_1 "Ear"
#define LSL_CHANNEL_TYPE_1 "audio"
#define LSL_CHANNEL_UNIT_1 "mv"

#define LSL_CHANNEL_LABEL_2 "Heart"
#define LSL_CHANNEL_TYPE_2 "audio"
#define LSL_CHANNEL_UNIT_2 "mv"

#define LSL_CHANNEL_LABEL_3 "Breath"
#define LSL_CHANNEL_TYPE_3 "audio"
#define LSL_CHANNEL_UNIT_3 "adc"

#define LSL_CHANNEL_LABEL_4 "AC_X"
#define LSL_CHANNEL_TYPE_4 "audio"
#define LSL_CHANNEL_UNIT_4 "mv"

#define LSL_CHANNEL_LABEL_5 "AC_Y"
#define LSL_CHANNEL_TYPE_5 "audio"
#define LSL_CHANNEL_UNIT_5 "mv"

#define LSL_CHANNEL_LABEL_6 "AC_Z"
#define LSL_CHANNEL_TYPE_6 "audio"
#define LSL_CHANNEL_UNIT_6 "mv"

#define LSL_CHANNEL_LABEL_7 "Therm"
#define LSL_CHANNEL_TYPE_7 "audio"
#define LSL_CHANNEL_UNIT_7 "mv"





/* Ring buffer */
#define RINGBUF_SIZE 1000

/*-----------------------------------*/


#endif //__CONFIG_H__
