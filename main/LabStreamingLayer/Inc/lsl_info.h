#ifndef __LSL_INFO_H__
#define __LSL_INFO_H__

#include <string.h>

#include "esp_timer.h"
#include "mxml.h"

#include "lsl_config.h"
#include "lsl_sample.h"

#include "wifi_config.h"



typedef struct{
	char name[16];
	char type[16];
	int channel_count;
	double nominal_srate;
	char channel_format_str[10];
	char source_id[16];
	char version[5]; //actually we use LSL version 1.10
	char v4address[16];
	int v4data_port;
	int v4service_port;
	char v6address[16];
	int v6data_port;
	int v6service_port;
	char uid[16];
	double created_at;
	char session_id[16];
	char hostname[16];
	//xml doc;
	
	
	
}lsl_info_t;

typedef struct{
		char label[10];
		char type[10];
		char unit[10];
	
}lsl_channel_info_t;

void lsl_info_constructor (lsl_info_t *lsl_info_s,
		lsl_channel_info_t *lsl_channel_info_1_s,
		lsl_channel_info_t *lsl_channel_info_2_s,
		lsl_channel_info_t *lsl_channel_info_3_s,
		lsl_channel_info_t *lsl_channel_info_4_s,
		lsl_channel_info_t *lsl_channel_info_5_s,
		lsl_channel_info_t *lsl_channel_info_6_s,
		lsl_channel_info_t *lsl_channel_info_7_s);
void create_xml_file (lsl_info_t *lsl_info_stream, char* xml_str, int size_str);
void create_xml_fullinfo_file (lsl_info_t *lsl_info_stream,
		lsl_channel_info_t *lsl_channel_1,
		lsl_channel_info_t *lsl_channel_2,
		lsl_channel_info_t *lsl_channel_3,
		lsl_channel_info_t *lsl_channel_4,
		lsl_channel_info_t *lsl_channel_5,
		lsl_channel_info_t *lsl_channel_6,
		lsl_channel_info_t *lsl_channel_7,
		char* xml_str, int size_str);

#endif
