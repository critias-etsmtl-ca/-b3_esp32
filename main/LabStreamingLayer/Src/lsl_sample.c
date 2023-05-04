#include "../../LabStreamingLayer/Inc/lsl_sample.h"

#include <string.h>

//Define the data format in a code number. The format depend of the size in byte of the data. It is define in LSL API (common.h)
char define_format (unsigned int data_size_byte){ 
	char format;
	
	switch (data_size_byte){
		case 1 : //char
			format = 6;
			break;
		case 2 : //int_16
			format = 5;
			break;
		case 4 :  // float_32
			format = 1;
			break;
		case 8 : //double
			format = 2;
			break;
			
		default : //undefined
			format = 0;
	}
	
	return format;
}

//Convert the data format in a string. It is used for the xml short info. 
void define_format_str (unsigned int data_size_byte, char *format_str){ 
	
	switch (data_size_byte){
		case 1 : //char
			strcpy(format_str,"int8");
			break;
		case 2 : //int_16
			strcpy(format_str,"int16");
			break;
		case 4 :  // float_32
			strcpy(format_str,"float32");
			break;
		case 8 : //double
			strcpy(format_str,"double64");
			break;
			
		default : //undefined
			strcpy(format_str,"undefined");
	}
	
}

/*
 * @brief
 * @param
 *
 */
//The FIFO is no longer used. It is replaced by a ring buffer
void Init_Sample_Fifo(lsl_sample_fifo_t *fifo, lsl_sample_t *lsl_sample_buffer, size_t size){
	fifo->lsl_sample_buffer = lsl_sample_buffer;
	fifo->size = size;
	fifo->index_get       = 0;
    fifo->index_put       = 0;
    fifo->sample_filled     = 0;	
}

void RAZ_Sample_Fifo(lsl_sample_fifo_t *fifo)
{
      fifo->index_get       = 0;
      fifo->index_put       = 0;
      fifo->sample_filled     = 0;
}

void PutInFifo(lsl_sample_fifo_t *fifo, lsl_sample_t lsl_sample)
{
       if(fifo->sample_filled < fifo->size){
            
            fifo->lsl_sample_buffer[fifo->index_put] = lsl_sample;
            if(fifo->index_put >= (fifo->size-1)){ 
                  fifo->index_put = 0;
            }else{
                  fifo->index_put++;
            }
            fifo->sample_filled++;
            
      }
      
}

lsl_sample_t GetFromFifo(lsl_sample_fifo_t* fifo)
{
  	lsl_sample_t lsl_sample;
      
	if(fifo->sample_filled > 0){
            
		lsl_sample = fifo->lsl_sample_buffer[fifo->index_get];
 	    fifo->sample_filled--;
        if(fifo->index_get >= (fifo->size-1)){
            fifo->index_get = 0;
        }
		else{
            fifo->index_get++;
        }
                        
    }
      
      return lsl_sample;
}
