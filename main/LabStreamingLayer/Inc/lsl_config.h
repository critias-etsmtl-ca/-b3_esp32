#ifndef __CONFIG_H__
#define __CONFIG_H__


#include "endian.h"
#include "freertos/FreeRTOS.h"
#include "freertos/ringbuf.h"
#include "freertos/queue.h"

#include "project_defines.h"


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

#define	DEVICE_ID "9"  //Device ID : in case of multiples devices with the same name
/*LSL info*/
#define LSL_NAME "B3 S"
#define LSL_TYPE "audio"
#define	LSL_SOURCE "mic"
#define	LSL_SESSION "default"
#define	LSL_HOSTNAME "ESP32"
#define	LSL_UID "test"		// unique ID
#define LSL_RATE 48000		// Nominal slew rate
#define LSL_DATA_SIZE 2		// LSL data format
#define LSL_NB_CHANNEL 7   // Number of channels transmitted by LSL
//LSL streamfeed
#define LSL_VERSION "110"
#define LSL_BYTE_ORDER BYTE_ORDER //ESP32 use little endian
#define LSL_SUPPRESS_SUBNORMALS "0"



/******LSL CHANNEL INFO********/
#define LSL_CHANNEL_LABEL_1 "Ear"
#define LSL_CHANNEL_TYPE_1 "PPG"
#define LSL_CHANNEL_UNIT_1 "mv"

#define LSL_CHANNEL_LABEL_2 "Heart"
#define LSL_CHANNEL_TYPE_2 "ECG"
#define LSL_CHANNEL_UNIT_2 "mv"

#define LSL_CHANNEL_LABEL_3 "Breath"
#define LSL_CHANNEL_TYPE_3 "Gauge"
#define LSL_CHANNEL_UNIT_3 "adc"

#define LSL_CHANNEL_LABEL_4 "Therm"
#define LSL_CHANNEL_TYPE_4 "Temperature"
#define LSL_CHANNEL_UNIT_4 "mv"

#define LSL_CHANNEL_LABEL_5 "AC_X"
#define LSL_CHANNEL_TYPE_5 "accelerometer"
#define LSL_CHANNEL_UNIT_5 "m/s^2"

#define LSL_CHANNEL_LABEL_6 "AC_Y"
#define LSL_CHANNEL_TYPE_6 "accelerometer"
#define LSL_CHANNEL_UNIT_6 "m/s^2"

#define LSL_CHANNEL_LABEL_7 "AC_Z"
#define LSL_CHANNEL_TYPE_7 "accelerometer"
#define LSL_CHANNEL_UNIT_7 "m/s^2"

/***** Ring buffer *******/



#define RINGBUF_SIZE 1000
/*----------------------*/


#endif //__CONFIG_H__
