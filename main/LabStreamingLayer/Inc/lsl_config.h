#ifndef __CONFIG_H__
#define __CONFIG_H__


#include "endian.h"
#include "freertos/FreeRTOS.h"
#include "freertos/ringbuf.h"
#include "freertos/queue.h"


#define CONFIG_IPV4 //on utilise IP version 4 et non version 6 (IPV6)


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
#define LSL_NAME "SINUS 1"
#define LSL_TYPE "audio 1"
#define	LSL_SOURCE "mic 1"
#define	LSL_SESSION "default 1"
#define	LSL_HOSTNAME "ESP32 01"
#define	LSL_UID "test 1"
#define LSL_RATE 1000
#define LSL_DATA_SIZE 2
#define LSL_NB_CHANNEL 9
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
