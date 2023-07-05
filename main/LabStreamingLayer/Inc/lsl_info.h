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

void lsl_info_constructor (lsl_info_t *lsl_info_s, lsl_channel_info_t *lsl_channel_1_info, lsl_channel_info_t *lsl_channel_2_info, char *name, char *type, int channel_count, double nominal_srate, unsigned int data_size_byte, char *source_id, char *version, char *v4address, int v4data_port, int v4service_port, char *v6address, int v6data_port, int v6service_port, char *uid, char *session_id, char *hostname, char *channel_1_label, char *channel_1_type, char *channel_1_unit, char *channel_2_label, char *channel_2_type, char *channel_2_unit);
void create_xml_file (lsl_info_t *lsl_info_stream, char* xml_str, int size_str);
void create_xml_fullinfo_file (lsl_info_t *lsl_info_stream, lsl_channel_info_t *lsl_channel_1_info, lsl_channel_info_t *lsl_channel_2_info, char* xml_str, int size_str);

#endif
