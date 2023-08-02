#include "../Inc/lsl_discovery.h"

#define TEST

static const char *TAG="Discovery_WIFI_CochlEEG";

/**
 * @brief Convertit une chaîne de caractères en un entier non signé de 16 bits (uint16_t).
 *
 * La fonction `convert_str_to_short()` prend en entrée une chaîne de caractères `val` qui représente un nombre en format de texte.
 * Elle convertit cette chaîne de caractères en un entier non signé de 16 bits (uint16_t) en utilisant la fonction `pow` pour la puissance de 10.
 * Elle retourne le résultat de la conversion.
 */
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


/**
 * @brief Décode une requête "shortinfo" reçue sur le serveur TCP.
 *
 * La fonction `decode_shortinfo_query()` prend en entrée un tampon de réception `rx_buffer`, sa longueur `len`,
 * un pointeur vers une chaîne de caractères `p_query_str`, un pointeur vers un entier non signé de 16 bits `p_udp_port`,
 * et un pointeur vers une chaîne de caractères `p_query_id`.
 * Elle décode la requête reçue dans le tampon `rx_buffer` pour extraire les informations pertinentes, notamment :
 * - Le `query_str`, qui est une chaîne de caractères vide dans cette fonction.
 * - Le `udp_port`, qui est un entier non signé de 16 bits obtenu en convertissant la chaîne de caractères `p_udp_port_str` reçue.
 * - Le `query_id`, qui est une chaîne de caractères obtenu à partir de `p_query_id_temp`.
 * La fonction retourne `true` si la requête est bien une requête "shortinfo", sinon elle retourne `false`.
 */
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


/**
 * @brief Décode une requête "streamfeed" reçue sur le serveur TCP.
 *
 * La fonction `decode_streamfeed_query()` prend en entrée un tampon de réception `rx_buffer` et un pointeur vers une structure `lsl_info_t` `p_lsl_info`.
 * Elle décode la requête reçue dans le tampon `rx_buffer` pour extraire les informations pertinentes, notamment :
 * - Le `version`, qui est une chaîne de caractères "110" dans cette fonction.
 * - Le `uid`, qui est un identifiant unique de l'inlet.
 * La fonction retourne `true` si la requête est bien une requête "streamfeed" valide pour l'inlet spécifié, sinon elle retourne `false`.
 */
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

/**
 * @brief Décode une requête "fullinfo" reçue sur le serveur TCP.
 *
 * La fonction `decode_fullinfo_query()` prend en entrée un tampon de réception `rx_buffer`.
 * Elle décode la requête reçue dans le tampon `rx_buffer` pour vérifier si c'est bien une requête "fullinfo".
 * La fonction retourne `true` si la requête est bien une requête "fullinfo", sinon elle retourne `false`.
 */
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

/**
 * @brief Crée un échantillon de test pour l'étape d'abonnement (subscription).
 *
 * La fonction `test_sample()` prend en entrée un décalage `offset` et une taille de données en bytes `data_size_byte`.
 * Elle génère un échantillon de test (`lsl_sample_t`) en utilisant le format défini par la fonction `define_format(data_size_byte)`.
 * L'échantillon de test contient des données spécifiques en fonction du format choisi.
 * La fonction retourne l'échantillon de test généré.
 */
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
