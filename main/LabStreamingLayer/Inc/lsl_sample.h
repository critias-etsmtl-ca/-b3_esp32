#ifndef __LSL_SAMPLE_H__
#define __LSL_SAMPLE_H__

#include "../../LabStreamingLayer/Inc/lsl_config.h"
#include "esp_system.h"

#define PORT_OUTLET_BASE 1025 // from socket_utils.h
#define RANGE_PORT_TCP 64000  // from socket_utils.h	

typedef struct {
	char format;
	double timestamp;
	int16_t data[LSL_NB_CHANNEL]; //remplacer par une union pour gérer les différents format de données 
} lsl_sample_t;

typedef struct {
	lsl_sample_t *lsl_sample_buffer;
	size_t size;
	unsigned char index_get;
	unsigned char index_put;
	unsigned char sample_filled;
	
} lsl_sample_fifo_t; // lsl_sample buffer (first in/first out)


char define_format (unsigned int data_size_byte);
void define_format_str (unsigned int data_size_byte, char *format_str);

//Fifo managing
void Init_Sample_Fifo(lsl_sample_fifo_t *fifo, lsl_sample_t *lsl_sample_buffer, size_t size);
void RAZ_Sample_Fifo(lsl_sample_fifo_t *fifo);
void PutInFifo(lsl_sample_fifo_t *fifo, lsl_sample_t lsl_sample);
lsl_sample_t GetFromFifo(lsl_sample_fifo_t *fifo);


#endif
