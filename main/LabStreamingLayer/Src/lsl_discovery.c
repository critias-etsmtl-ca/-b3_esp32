#include "../../LabStreamingLayer/Inc/lsl_discovery.h"

#include <stdint.h>
#include <string.h>
#include <math.h>
#include <esp_system.h>

#include "../../LabStreamingLayer/Inc/lsl_config.h"
#include "../../LabStreamingLayer/Inc/lsl_sample.h"
#include "esp_log.h"




#define TEST

static const char *TAG="Discovery_WIFI_CochlEEG";

uint16_t convert_str_to_short(char *val){
	int len;
	int i;
	uint16_t result=0;
	uint16_t digit;
	
	len= strlen(val);
	
	for(i=0;i<len;i++){
		digit= val[i]-48;
		result+= digit * pow(10, len-(i+1));
	}
	return result;
}

bool decode_shortinfo_query(char* rx_buffer, int len,char* p_query_str, uint16_t *p_udp_port,char *p_query_id){ //maybe the query_str need to be check by our outlet, for the moment i am not sure
	char rx_copy[128];
	stpcpy(rx_copy,rx_buffer);
	char *p_header=NULL; //expect to be "LSL:shortinfo\r\n"
	char *p_udp_port_str=NULL; //udp port of inlet in string format, need to be converted in integer
	char *p_query_id_temp=NULL; // identifier of the query  (string)
	char *p_temp=NULL; // udp_port_str and query_id are separed by a space and not "\r\n" (we can replace p_temp by p_udp_port_str to optimize memory space)
	
	char delim[3]="\r\n";
	
	//decode the rx frame
	p_header = strtok(rx_copy, delim);
	
	//check if the frame is an info request
	if(0!= strcmp(p_header,"LSL:shortinfo")){
		ESP_LOGE(TAG,"Bad short_info header. Header is : %s", p_header);
		return false; //it is not a short_info request	
	}
	p_query_str = strtok(NULL, delim);
	p_temp = strtok(NULL, delim);
	p_udp_port_str = strtok(p_temp," "); //delimiter is a white space
	p_query_id_temp = strtok(NULL," ");
	
	//doesn't check if query match
	// for the moment, we do nothing
	strcpy(p_query_str,"");
	//extract udp port
	*p_udp_port = convert_str_to_short(p_udp_port_str);
	
	//extract querry_id
	strcpy(p_query_id,p_query_id_temp);
	return true;
}

bool decode_streamfeed_query(char *rx_buffer, lsl_info_t *p_lsl_info){ //see tcp_server.h
	
	char rx_copy[400]; //maximal size of tcp rx_buffer;
	strcpy(rx_copy,rx_buffer);
	
	char *p_header=NULL; //expect to be "LSL:streamfeed/"
	char *p_version=NULL; //expect to be 110. We use version 1.10
	char *p_uid=NULL; //expect to be the UID of the outlet.
	
	//decode the rx message
	p_header=strtok(rx_buffer,"/ \r\n");
	if (0!= strcmp(p_header,"LSL:streamfeed")){
		ESP_LOGI(TAG,"TCP request is not a streamfeed query");
		return false;
	}
	p_version=strtok(NULL," ");
	p_uid=strtok(NULL,"\r\n");
	
	
	if(0!=strcmp(p_version,"110")){
		ESP_LOGI(TAG,"Inlet version is not 1.10");
		return false;
	}
	if(0!=strcmp(p_uid,p_lsl_info->uid)){
		ESP_LOGI(TAG,"The stream requested is not this one. Bad UID");
		return false;
	}
	

	
	return true;
	
}

bool decode_fullinfo_query(char *rx_buffer){
	
	char rx_copy[400]; //maximal size of tcp rx_buffer;
	strcpy(rx_copy,rx_buffer);
	
	char *p_header=NULL; //expect to be "LSL:streamfeed/"
	
	//decode the rx message
	p_header=strtok(rx_copy,"/ \r\n");
	if (0!= strcmp(p_header,"LSL:fullinfo")){
		ESP_LOGI(TAG,"TCP request is not a full_info query");
		return false;
	}
	
	return true;
}


//Creat a test sample for the subcription step. 
lsl_sample_t test_sample(int offset,  unsigned int data_size_byte){ //for connection, see sample.h
	
	lsl_sample_t sample_test;
	sample_test.format = define_format(data_size_byte);
	sample_test.timestamp = 123456.789;
	
	int i;
	
	switch(sample_test.format){
		case 0x01 :
			for(i=0;i<LSL_NB_CHANNEL;i++){
				sample_test.data[i]=((float)i + (float)offset) * (i%2==0 ? 1 : -1);
			}
			break;
		
		case 0x02 :
			for(i=0;i<LSL_NB_CHANNEL;i++){
				sample_test.data[i]=(i + offset + 16777217) * (i%2==0 ? 1 : -1);
			}
			break;
		
		case 0x05 :
			for(i=0;i<LSL_NB_CHANNEL;i++){
				sample_test.data[i]=(int16_t)(((i + offset + 257)%32767) * (i%2==0 ? 1 : -1));
			}
			break;
		
		case 0x06 :
			for(i=0;i<LSL_NB_CHANNEL;i++){
				sample_test.data[i]=(int8_t)(((i + offset + 1)%127) * (i%2==0 ? 1 : -1));
			}
			break;
		
		default :
			for(i=0;i<LSL_NB_CHANNEL;i++){
				sample_test.data[i]=0;
			}
			break;
		
	}
	
	return sample_test;
}
