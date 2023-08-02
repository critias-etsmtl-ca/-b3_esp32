#include "../Inc/lsl_synchronization.h"


static const char *TAG="LSL_Synchronization";

/**
 * @brief Répond à une requête de données temporelles (timedata) en renvoyant les informations de temps d'inlet, de réception et d'envoi.
 *
 * La fonction `timedata_responder` prend en entrée le tampon de réception `rx_buffer`, qui est supposé contenir la requête timedata.
 * Elle renvoie la réponse dans le tampon de transmission `tx_buffer`, qui sera renvoyé au client après traitement de la requête.
 * Le timestamp fourni en argument est utilisé pour inclure les informations de temps dans la réponse.
 * La réponse est formatée en utilisant des espaces pour séparer les différents champs : "query_id time_inlet time_reception time_send".
 *
 * @param rx_buffer Le tampon de réception contenant la requête timedata.
 * @param tx_buffer Le tampon de transmission où la réponse sera stockée.
 * @param timestamp Le timestamp à inclure dans la réponse.
 * @return true si la réponse a été correctement construite, false sinon (si la requête n'est pas une requête timedata).
 */
bool timedata_responder(char *rx_buffer, char *tx_buffer, double timestamp){ //expect to receiv timedata query
	
	char rx_copy[400]; //maximal size of tcp rx_buffer;
	strcpy(rx_copy,rx_buffer);

	char *p_header=NULL;
	char *p_query_id=NULL;
	char *p_inlet_time=NULL;
	char receipt_time_str[14];
	char send_time_str[14];
	//double send_time;
	
	p_header=strtok(rx_copy,"\r\n");
	
	if (0!= strcmp(p_header,"LSL:timedata")){
		ESP_LOGI(TAG,"UDP request is not a timedata query");
		return false;
	}
	
	p_query_id=strtok(NULL," ");
	p_inlet_time=strtok(NULL,"\r\n");

//build the reply message "white space"+query_id + time_inlet + time_reception + time_send out
	strcpy(tx_buffer," ");
	strcat(tx_buffer,p_query_id);

	strcat(tx_buffer," ");
	strcat(tx_buffer,p_inlet_time);
	
	//gcvt(timestamp,13,receipt_time_str); //convert the time into a string with 13 digits
	strcat(tx_buffer," ");
	strcat(tx_buffer,receipt_time_str);
	//send_time=esp_timer_get_time()/1000000.0; //get time in seconde
	//gcvt(send_time,13,send_time_str);
	strcat(tx_buffer," ");
	strcat(tx_buffer,send_time_str);
	
	return true;
}
