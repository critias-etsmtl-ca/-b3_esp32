#ifndef __LSL_DISCOVERY_H__
#define __LSL_DISCOVERY_H__

#include "esp_system.h"

#include "../../LabStreamingLayer/Inc/lsl_info.h"
#include "../../LabStreamingLayer/Inc/lsl_sample.h"

#include "lwip/sockets.h"

typedef struct {
	in_addr_t mcast_group;
	in_addr_t any_addr;
	
}mreq;

uint16_t convert_str_to_short(char *val);
bool decode_shortinfo_query(char* rx_buffer, int len,char* query_str, uint16_t *p_udp_port,char *query_id);
bool decode_streamfeed_query(char *rx_buffer, lsl_info_t *p_lsl_info);
bool decode_fullinfo_query(char *rx_buffer);
lsl_sample_t test_sample(int offset,  unsigned int data_size_byte);

#endif
