#include "../Inc/lsl_info.h"

extern char* ip4;

/**
 * @brief Constructeur pour initialiser la structure lsl_info_t et les structures lsl_channel_info_t.
 *
 * La fonction `lsl_info_constructor()` initialise une structure lsl_info_t et sept structures lsl_channel_info_t avec des valeurs prédéfinies.
 * Les informations telles que le nom du flux, le type, le nombre de canaux, le taux nominal d'échantillonnage, etc., sont définies en utilisant des macros définies ailleurs dans le code.
 * Cette fonction utilise également la fonction `define_format_str()` pour déterminer le format des données en fonction de la taille des échantillons.
 * Les canaux 1 à 7 sont initialisés avec des informations spécifiques pour chaque canal, telles que les étiquettes, les types et les unités des données.
 * Enfin, la fonction remplit le reste des informations relatives à la source et à l'adresse IP pour le flux.
 *
 * @param lsl_info_s Un pointeur vers la structure lsl_info_t pour stocker les informations sur le flux.
 * @param lsl_channel_X Un pointeur vers la structure lsl_channel_info_t correspondant au canal X (X allant de 1 à 7) pour stocker les informations sur le canal X.
 *
 */
void lsl_info_constructor (lsl_info_t *lsl_info_s,
		lsl_channel_info_t *lsl_channel_info_1_s,
		lsl_channel_info_t *lsl_channel_info_2_s,
		lsl_channel_info_t *lsl_channel_info_3_s,
		lsl_channel_info_t *lsl_channel_info_4_s,
		lsl_channel_info_t *lsl_channel_info_5_s,
		lsl_channel_info_t *lsl_channel_info_6_s,
		lsl_channel_info_t *lsl_channel_info_7_s){
	//info stream

	strcpy(lsl_info_s->name,LSL_NAME);
	strcat(lsl_info_s->name,DEVICE_ID);

	strcpy(lsl_info_s->type,LSL_TYPE);
	lsl_info_s->channel_count = LSL_NB_CHANNEL ;
	lsl_info_s->nominal_srate = LSL_RATE;
	define_format_str(LSL_DATA_SIZE, lsl_info_s->channel_format_str);
	strcpy(lsl_info_s->source_id,LSL_SOURCE);
	strcpy(lsl_info_s->version, "1.10");
	strcpy(lsl_info_s->v4address,get_ip());
	lsl_info_s->v4data_port = LSL_DATA_PORT;
	lsl_info_s->v4service_port = LSL_SERVICE_PORT;
	strcpy(lsl_info_s->v6address,"");
	lsl_info_s->v6data_port=LSL_DATA_PORT; //tcp_server() in main_wifi.c
	lsl_info_s->v6service_port=LSL_SERVICE_PORT;


	strcpy(lsl_info_s->uid,LSL_UID);
	strcat(lsl_info_s->uid,DEVICE_ID);

	lsl_info_s->created_at= esp_timer_get_time();

	strcpy(lsl_info_s->session_id,get_ip());
	//strcat(lsl_info_s->session_id,DEVICE_ID);


	strcpy(lsl_info_s->hostname,LSL_HOSTNAME);
	//channel 1
	strcpy(lsl_channel_info_1_s->label,LSL_CHANNEL_LABEL_1);
	strcpy(lsl_channel_info_1_s->type,LSL_CHANNEL_TYPE_1);
	strcpy(lsl_channel_info_1_s->unit,LSL_CHANNEL_UNIT_1);
	//channel 2
	strcpy(lsl_channel_info_2_s->label,LSL_CHANNEL_LABEL_2);
	strcpy(lsl_channel_info_2_s->type,LSL_CHANNEL_TYPE_2);
	strcpy(lsl_channel_info_2_s->unit,LSL_CHANNEL_UNIT_2);
	
	//channel 3
	strcpy(lsl_channel_info_3_s->label,LSL_CHANNEL_LABEL_3);
	strcpy(lsl_channel_info_3_s->type,LSL_CHANNEL_TYPE_3);
	strcpy(lsl_channel_info_3_s->unit,LSL_CHANNEL_UNIT_3);

	//channel 4
	strcpy(lsl_channel_info_4_s->label,LSL_CHANNEL_LABEL_4);
	strcpy(lsl_channel_info_4_s->type,LSL_CHANNEL_TYPE_4);
	strcpy(lsl_channel_info_4_s->unit,LSL_CHANNEL_UNIT_4);

	//channel 5
	strcpy(lsl_channel_info_5_s->label,LSL_CHANNEL_LABEL_5);
	strcpy(lsl_channel_info_5_s->type,LSL_CHANNEL_TYPE_5);
	strcpy(lsl_channel_info_5_s->unit,LSL_CHANNEL_UNIT_5);

	//channel 6
	strcpy(lsl_channel_info_6_s->label,LSL_CHANNEL_LABEL_6);
	strcpy(lsl_channel_info_6_s->type,LSL_CHANNEL_TYPE_6);
	strcpy(lsl_channel_info_6_s->unit,LSL_CHANNEL_UNIT_6);

	//channel 7
	strcpy(lsl_channel_info_7_s->label,LSL_CHANNEL_LABEL_7);
	strcpy(lsl_channel_info_7_s->type,LSL_CHANNEL_TYPE_7);
	strcpy(lsl_channel_info_7_s->unit,LSL_CHANNEL_UNIT_7);


}


/**
 * @brief Crée un fichier XML en utilisant les informations fournies dans la structure lsl_info_t.
 *
 * La fonction `create_xml_file` génère un fichier XML sous forme de chaîne de caractères en utilisant les informations fournies dans la structure `lsl_info_t` (lsl_info_stream). Elle utilise la bibliothèque mxml pour générer le fichier XML.
 * Les informations du flux telles que le nom, le type, le nombre de canaux, le taux d'échantillonnage nominal, etc., sont ajoutées en tant qu'éléments dans le fichier XML.
 * Le contenu du fichier XML est stocké dans la chaîne `xml_str`, qui doit être suffisamment grande pour contenir le fichier complet. La taille de la chaîne `xml_str` est spécifiée par `size_str`.
 *
 * @param lsl_info_stream Un pointeur vers la structure lsl_info_t contenant les informations du flux.
 * @param xml_str Un pointeur vers la chaîne de caractères où le fichier XML généré sera stocké.
 * @param size_str La taille de la chaîne `xml_str`.
 */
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


/**
 * @brief Crée un fichier XML complet en utilisant les informations fournies dans les structures lsl_info_t et lsl_channel_info_t.
 *
 * La fonction `create_xml_fullinfo_file` génère un fichier XML complet sous forme de chaîne de caractères en utilisant les informations fournies dans la structure `lsl_info_t` (lsl_info_stream) ainsi que les sept structures `lsl_channel_info_t` correspondant aux canaux.
 * Elle utilise la bibliothèque mxml pour générer le fichier XML.
 * Les informations du flux et les informations de chaque canal (étiquettes, unités, types) sont ajoutées en tant qu'éléments dans le fichier XML.
 * Le contenu du fichier XML est stocké dans la chaîne `xml_str`, qui doit être suffisamment grande pour contenir le fichier complet. La taille de la chaîne `xml_str` est spécifiée par `size_str`.
 *
 * @param lsl_info_stream Un pointeur vers la structure lsl_info_t contenant les informations du flux.
 * @param lsl_channel_X Un pointeur vers la structure lsl_channel_info_t correspondant au canal X (X allant de 1 à 7).
 * @param xml_str Un pointeur vers la chaîne de caractères où le fichier XML généré sera stocké.
 * @param size_str La taille de la chaîne `xml_str`.
 */
void create_xml_fullinfo_file (lsl_info_t *lsl_info_stream,
		lsl_channel_info_t *lsl_channel_1,
		lsl_channel_info_t *lsl_channel_2,
		lsl_channel_info_t *lsl_channel_3,
		lsl_channel_info_t *lsl_channel_4,
		lsl_channel_info_t *lsl_channel_5,
		lsl_channel_info_t *lsl_channel_6,
		lsl_channel_info_t *lsl_channel_7,
		char* xml_str, int size_str){
	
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
	
	/*************** Channel 1 ********************/
	channel = mxmlNewElement(channels, "channel");
	label = mxmlNewElement(channel, "label");
	unit = mxmlNewElement(channel, "unit");
	sub_type = mxmlNewElement(channel, "type");
	mxmlNewText(label, 0, lsl_channel_1->label);
	mxmlNewText(sub_type, 0, lsl_channel_1->type);
	mxmlNewText(unit, 0, lsl_channel_1->unit);

	/*************** Channel 2 ********************/
	channel = mxmlNewElement(channels, "channel");
	label = mxmlNewElement(channel, "label");
	unit = mxmlNewElement(channel, "unit");
	sub_type = mxmlNewElement(channel, "type");
	mxmlNewText(label, 0, lsl_channel_2->label);
	mxmlNewText(sub_type, 0, lsl_channel_2->type);
	mxmlNewText(unit, 0, lsl_channel_2->unit);

	/*************** Channel 3 ********************/
	channel = mxmlNewElement(channels, "channel");
	label = mxmlNewElement(channel, "label");
	unit = mxmlNewElement(channel, "unit");
	sub_type = mxmlNewElement(channel, "type");
	mxmlNewText(label, 0, lsl_channel_3->label);
	mxmlNewText(sub_type, 0, lsl_channel_3->type);
	mxmlNewText(unit, 0, lsl_channel_3->unit);

	/*************** Channel 4 ********************/
	channel = mxmlNewElement(channels, "channel");
	label = mxmlNewElement(channel, "label");
	unit = mxmlNewElement(channel, "unit");
	sub_type = mxmlNewElement(channel, "type");
	mxmlNewText(label, 0, lsl_channel_4->label);
	mxmlNewText(sub_type, 0, lsl_channel_4->type);
	mxmlNewText(unit, 0, lsl_channel_4->unit);

	/*************** Channel 5 ********************/
	channel = mxmlNewElement(channels, "channel");
	label = mxmlNewElement(channel, "label");
	unit = mxmlNewElement(channel, "unit");
	sub_type = mxmlNewElement(channel, "type");
	mxmlNewText(label, 0, lsl_channel_5->label);
	mxmlNewText(sub_type, 0, lsl_channel_5->type);
	mxmlNewText(unit, 0, lsl_channel_5->unit);

	/*************** Channel 6 ********************/
	channel = mxmlNewElement(channels, "channel");
	label = mxmlNewElement(channel, "label");
	unit = mxmlNewElement(channel, "unit");
	sub_type = mxmlNewElement(channel, "type");
	mxmlNewText(label, 0, lsl_channel_6->label);
	mxmlNewText(sub_type, 0, lsl_channel_6->type);
	mxmlNewText(unit, 0, lsl_channel_6->unit);


	/*************** Channel 7 ********************/
	channel = mxmlNewElement(channels, "channel");
	label = mxmlNewElement(channel, "label");
	unit = mxmlNewElement(channel, "unit");
	sub_type = mxmlNewElement(channel, "type");
	mxmlNewText(label, 0, lsl_channel_7->label);
	mxmlNewText(sub_type, 0, lsl_channel_7->type);
	mxmlNewText(unit, 0, lsl_channel_7->unit);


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
