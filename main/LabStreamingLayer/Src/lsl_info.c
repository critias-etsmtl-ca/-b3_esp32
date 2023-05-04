#include <string.h>

#include "esp_timer.h"

#include "../../LabStreamingLayer/Inc/lsl_info.h"




#include "../../LabStreamingLayer/Inc/lsl_config.h"

//Load the configuration of the outlet
void lsl_info_constructor (lsl_info_t *lsl_info_s, lsl_channel_info_t *lsl_channel_info_1_s, lsl_channel_info_t *lsl_channel_info_2_s, char *name, char *type, int channel_count, double nominal_srate, unsigned int data_size_byte, char *source_id, char *version, char *v4address, int v4data_port, int v4service_port, char *v6address, int v6data_port, int v6service_port, char *uid, char *session_id, char *hostname, char *channel_1_label, char *channel_1_type, char *channel_1_unit, char *channel_2_label, char *channel_2_type, char *channel_2_unit){
	//info stream
	strcpy(lsl_info_s->name,name);
	strcpy(lsl_info_s->type,type);
	lsl_info_s->channel_count = channel_count ;
	lsl_info_s->nominal_srate = nominal_srate;
	define_format_str(data_size_byte, lsl_info_s->channel_format_str);
	strcpy(lsl_info_s->source_id,source_id);
	strcpy(lsl_info_s->version, version);
	strcpy(lsl_info_s->v4address,v4address);
	lsl_info_s->v4data_port = v4data_port;
	lsl_info_s->v4service_port = v4service_port;
	strcpy(lsl_info_s->v6address,v6address);
	lsl_info_s->v6data_port=v6data_port; //tcp_server() in main_wifi.c
	lsl_info_s->v6service_port=v6service_port;
	strcpy(lsl_info_s->uid,uid);
	lsl_info_s->created_at= esp_timer_get_time();
	strcpy(lsl_info_s->session_id,session_id);
	strcpy(lsl_info_s->hostname,hostname);
	//channel 1
	strcpy(lsl_channel_info_1_s->label,channel_1_label);
	strcpy(lsl_channel_info_1_s->type,channel_1_type);
	strcpy(lsl_channel_info_1_s->unit,channel_1_unit);
	//channel 2
	strcpy(lsl_channel_info_2_s->label,channel_2_label);
	strcpy(lsl_channel_info_2_s->type,channel_2_type);
	strcpy(lsl_channel_info_2_s->unit,channel_2_unit);
	
}

//creat the xml file for the discovery step. It containts the informations about the outlet
void create_xml_file (lsl_info_t *lsl_info_stream, char* xml_str, int size_str){
	
	//Create the xml nodes
	mxml_node_t *xml; 
	mxml_node_t *info;
	mxml_node_t *name;
	mxml_node_t *type;
	mxml_node_t *channel_count;
	mxml_node_t *nominal_srate;
	mxml_node_t *channel_format;
	mxml_node_t *source_id;
	mxml_node_t *version;
	mxml_node_t *created_at;
	mxml_node_t *uid;
	mxml_node_t *session_id;
	mxml_node_t *hostname;
	mxml_node_t *v4addresse;	
	mxml_node_t *v4data_port;	
	mxml_node_t *v4service_port;
	mxml_node_t *v6address;
	mxml_node_t *v6data_port;
	mxml_node_t *v6service_port;
	mxml_node_t *desc;
	
	//Creat the structur of the xml file
	xml = mxmlNewXML("1.0");
	info = mxmlNewElement(xml,"info");
	name = mxmlNewElement(info,"name");
	type = mxmlNewElement(info,"type");
	channel_count = mxmlNewElement(info,"channel_count");
	nominal_srate = mxmlNewElement(info,"nominal_srate");
	channel_format = mxmlNewElement(info,"channel_format");
	source_id = mxmlNewElement(info,"source_id");
	version = mxmlNewElement(info,"version");
	created_at = mxmlNewElement(info,"created_at");
	uid = mxmlNewElement(info,"uid");
	session_id = mxmlNewElement(info,"session_id");
	hostname = mxmlNewElement(info,"hostname"); //name of the source
	v4addresse = mxmlNewElement(info,"v4addresse");
	v4data_port = mxmlNewElement(info,"v4data_port");
	v4service_port = mxmlNewElement(info,"v4service_port");
	v6address = mxmlNewElement(info,"v6address");
	v6data_port = mxmlNewElement(info,"v6data_port");
	v6service_port = mxmlNewElement(info,"v6service_port");
	desc = mxmlNewElement(info,"desc");
	
	//Fill the file
	mxmlNewText(name,0,lsl_info_stream->name);
	mxmlNewText(type,0,lsl_info_stream->type);
	mxmlNewInteger(channel_count,lsl_info_stream->channel_count);
	mxmlNewInteger(nominal_srate,lsl_info_stream->nominal_srate);
	mxmlNewText(channel_format,0,lsl_info_stream->channel_format_str);
	mxmlNewText(source_id,0,lsl_info_stream->source_id);
	mxmlNewText(version,0,lsl_info_stream->version);
	mxmlNewReal(created_at,lsl_info_stream->created_at);
	mxmlNewText(uid,0,lsl_info_stream->uid);
	mxmlNewText(session_id,0,lsl_info_stream->session_id);
	mxmlNewText(hostname,0,lsl_info_stream->hostname);
	mxmlNewText(v4addresse,0,lsl_info_stream->v4address);
	mxmlNewInteger(v4data_port,lsl_info_stream->v4data_port);
	mxmlNewInteger(v4service_port,lsl_info_stream->v4service_port);
	mxmlNewText(v6address,0,lsl_info_stream->v6address);
	mxmlNewInteger(v6data_port,lsl_info_stream->v6data_port);
	mxmlNewInteger(v6service_port,lsl_info_stream->v6service_port);
	
	//Convert the xml file in a string
	mxmlSaveString(xml, xml_str,size_str, MXML_NO_CALLBACK);
	
	//Delete XML file. It remains save in the string
	mxmlDelete(xml);
};

//Create the xml file for the subscription step. It contains the informations about the outlet and the channels
void create_xml_fullinfo_file (lsl_info_t *lsl_info_stream, lsl_channel_info_t *lsl_channel_1_info, lsl_channel_info_t *lsl_channel_2_info, char* xml_str, int size_str){
	
	//Create the xml nodes
	mxml_node_t *xml; 
	mxml_node_t *info;
	mxml_node_t *name;
	mxml_node_t *type;
	mxml_node_t *channel_count;
	mxml_node_t *nominal_srate;
	mxml_node_t *channel_format;
	mxml_node_t *source_id;
	mxml_node_t *version;
	mxml_node_t *created_at;
	mxml_node_t *uid;
	mxml_node_t *session_id;
	mxml_node_t *hostname;
	mxml_node_t *v4addresse;	
	mxml_node_t *v4data_port;	
	mxml_node_t *v4service_port;
	mxml_node_t *v6address;
	mxml_node_t *v6data_port;
	mxml_node_t *v6service_port;
	mxml_node_t *desc;
	mxml_node_t *manufacturer;
	mxml_node_t *channels;
	mxml_node_t *channel;
	mxml_node_t *label;
	mxml_node_t *unit;
	mxml_node_t *sub_type;
	
	//Organize the xml file
	xml = mxmlNewXML("1.0");
	info = mxmlNewElement(xml,"info");
	name = mxmlNewElement(info,"name");
	type = mxmlNewElement(info,"type");
	channel_count = mxmlNewElement(info,"channel_count");
	nominal_srate = mxmlNewElement(info,"nominal_srate");
	channel_format = mxmlNewElement(info,"channel_format");
	source_id = mxmlNewElement(info,"source_id");
	version = mxmlNewElement(info,"version");
	created_at = mxmlNewElement(info,"created_at");
	uid = mxmlNewElement(info,"uid");
	session_id = mxmlNewElement(info,"session_id");
	hostname = mxmlNewElement(info,"hostname"); //name of the source
	v4addresse = mxmlNewElement(info,"v4addresse");
	v4data_port = mxmlNewElement(info,"v4data_port");
	v4service_port = mxmlNewElement(info,"v4service_port");
	v6address = mxmlNewElement(info,"v6address");
	v6data_port = mxmlNewElement(info,"v6data_port");
	v6service_port = mxmlNewElement(info,"v6service_port");
	desc = mxmlNewElement(info,"desc");
	manufacturer=mxmlNewElement(desc,"manufacturer");
	channels=mxmlNewElement(desc,"channels");
	
	//create each channel for(i=0,i<LSL_NB_CHANNEL,i++)
	channel=mxmlNewElement(channels,"channel");
	label=mxmlNewElement(channel,"label");
	unit=mxmlNewElement(channel,"unit");
	sub_type=mxmlNewElement(channel,"type");
	mxmlNewText(label,0,lsl_channel_1_info->label);
	mxmlNewText(sub_type,0,lsl_channel_1_info->type);	
	mxmlNewText(unit,0,lsl_channel_1_info->unit);

	channel=mxmlNewElement(channels,"channel");
	label=mxmlNewElement(channel,"label");
	unit=mxmlNewElement(channel,"unit");
	sub_type=mxmlNewElement(channel,"type");
	mxmlNewText(label,0,lsl_channel_2_info->label);
	mxmlNewText(sub_type,0,lsl_channel_2_info->type);	
	mxmlNewText(unit,0,lsl_channel_2_info->unit);	
	
	//create the information
	mxmlNewText(name,0,lsl_info_stream->name);
	mxmlNewText(type,0,lsl_info_stream->type);
	mxmlNewInteger(channel_count,lsl_info_stream->channel_count);
	mxmlNewInteger(nominal_srate,lsl_info_stream->nominal_srate);
	mxmlNewText(channel_format,0,lsl_info_stream->channel_format_str);
	mxmlNewText(source_id,0,lsl_info_stream->source_id);
	mxmlNewText(version,0,lsl_info_stream->version);
	mxmlNewReal(created_at,lsl_info_stream->created_at);
	mxmlNewText(uid,0,lsl_info_stream->uid);
	mxmlNewText(session_id,0,lsl_info_stream->session_id);
	mxmlNewText(hostname,0,lsl_info_stream->hostname);
	mxmlNewText(v4addresse,0,lsl_info_stream->v4address);
	mxmlNewInteger(v4data_port,lsl_info_stream->v4data_port);
	mxmlNewInteger(v4service_port,lsl_info_stream->v4service_port);
	mxmlNewText(v6address,0,lsl_info_stream->v6address);
	mxmlNewInteger(v6data_port,lsl_info_stream->v6data_port);
	mxmlNewInteger(v6service_port,lsl_info_stream->v6service_port);

	
	//Convert the xml file in a string
	mxmlSaveString(xml, xml_str,size_str, MXML_NO_CALLBACK);
	
	//Delete XML file. It remains save in the string.
	mxmlDelete(xml);
};
