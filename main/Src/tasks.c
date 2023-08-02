#include "tasks.h"

static const char *TAG_TIME_SYNC="TIME_SYNC";
static const char *TAG_UDP="UDP_SERVER";
static const char *TAG_STREAM_DATA="STREAM_DATA";
static const char *TAG_HANDEL_SOCKET="HANDEL_SOCKET";
static const char *TAG_TCP="TCP_SERVER";
static const char *TAG_RX="RX_TASK";


extern int pull_flag;



int time_sync_sock;
QueueHandle_t queue1;
uint8_t* data_RX;


lsl_info_t lsl_audio_info;
lsl_channel_info_t lsl_audio_channel_1;
lsl_channel_info_t lsl_audio_channel_2;
lsl_channel_info_t lsl_audio_channel_3;
lsl_channel_info_t lsl_audio_channel_4;
lsl_channel_info_t lsl_audio_channel_5;
lsl_channel_info_t lsl_audio_channel_6;
lsl_channel_info_t lsl_audio_channel_7;


char lsl_shortinfo_xml[_XML_FILE_SIZE];
char lsl_fullinfo_xml[_XML_FILE_SIZE*2];


/**
 * @brief Tâche pour la synchronisation du temps.
 *
 * La fonction `time_sync_task` est une tâche qui gère la synchronisation du temps en répondant aux requêtes de synchronisation
 * reçues sur le port de service LSL (`LSL_SERVICE_PORT`). Elle utilise un socket UDP pour recevoir les requêtes et répondre avec
 * un message contenant les horodatages nécessaires pour la synchronisation.
 *
 * @param pvParam Paramètres de la tâche (non utilisés ici).
 */
void time_sync_task(void *pvParam){

	char rx_buffer[128];
	char tx_buffer[128];
	int addr_family;
    int ip_protocol;
	double receipt_timestamp;

	while (1)
	{
		struct sockaddr_in RespSockAddr;
		RespSockAddr.sin_addr.s_addr = htonl(INADDR_ANY);
		RespSockAddr.sin_family = AF_INET;
		RespSockAddr.sin_port = htons(LSL_SERVICE_PORT);
		addr_family = AF_INET;
		ip_protocol = IPPROTO_IP;

		time_sync_sock = socket(addr_family, SOCK_DGRAM, ip_protocol);

		if (time_sync_sock < 0) {	 ESP_LOGE(TAG_TIME_SYNC, "Unable to create socket: errno %d", errno); 	break;	}
        ESP_LOGI(TAG_TIME_SYNC, "Socket Time sync created");

		int err = bind(time_sync_sock, (struct sockaddr *)&RespSockAddr, sizeof(RespSockAddr));

        if (err < 0) {	ESP_LOGE(TAG_TIME_SYNC, "Socket unable to bind: errno %d", errno); }

        ESP_LOGI(TAG_TIME_SYNC, "Socket Time sync binded");
		struct sockaddr_in sourceAddr; // Large enough for both IPv4 or IPv6
        socklen_t socklen = sizeof(sourceAddr);
		int len;

        while (1)
        {
            len = recvfrom(time_sync_sock, rx_buffer, sizeof(rx_buffer) - 1, 0, (struct sockaddr *)&sourceAddr, &socklen); //expecting to receiv the query from inlet, need to add a decode function to reply
			receipt_timestamp=esp_timer_get_time()/1000000.0; //get time in seconde

            if (len < 0)
            {
                ESP_LOGE(TAG_TIME_SYNC, "recvfrom failed: errno %d", errno);
                break;
            }
            else
            {
				 if(timedata_responder(rx_buffer,tx_buffer,receipt_timestamp))
				 {
					int err = sendto(time_sync_sock, tx_buffer, strlen(tx_buffer), 0, (struct sockaddr *)&sourceAddr, sizeof(sourceAddr));
					if (err < 0)
					{
						ESP_LOGE(TAG_TIME_SYNC, "Error occured during sending: errno %d", errno);
						break;
					}
				}
			}
        }


    }

    vTaskDelete(NULL);

}

/**
 * @brief Tâche pour le serveur UDP.
 *
 * La fonction `udp_server_task` est une tâche qui gère les requêtes UDP pour le serveur de découverte LSL (LabStreamingLayer).
 * Elle reçoit les requêtes sur le port de découverte spécifié (`LSL_DISCOVERY_PORT`) et répond avec les informations de court info LSL.
 *
 * @param pvParameters Paramètres de la tâche (non utilisés ici).
 */
void udp_server_task(void *pvParameters){

    char rx_buffer[128]; //receive message
	char discovery_str[700]; //reply message
    int addr_family;
    int ip_protocol;

	// option to IGMP server
	int optval = 1;

    //mreq opt_mreq;
	//opt_mreq.any_addr=INADDR_ANY;

    ip_mreq mreq;

	//LSL info
	uint16_t udp_port=0; //UDP port to reply short_info
	char query_str[500]; //For the first connection, the request is empty, but in case of reconnection the request contains all the information of the stream
	char query_id[50]; // X digits + \r\n+\0


    while (1) {


        struct sockaddr_in MultiSockAddr;
		struct sockaddr_in RespSockAddr;

        MultiSockAddr.sin_addr.s_addr = htonl(0x00000000);// htonl(0x00000000);// //IP : 239.255.172.215 // 239.254.254.254 effefefe
        MultiSockAddr.sin_family = AF_INET;
        MultiSockAddr.sin_port = htons(LSL_DISCOVERY_PORT);
        addr_family = AF_INET;
        ip_protocol = IPPROTO_UDP; //IPPROTO_IP doit fonctionner aussi.

		RespSockAddr.sin_addr.s_addr = htonl(INADDR_ANY);
        RespSockAddr.sin_family = AF_INET;
        //random port to reply
        addr_family = AF_INET;
        ip_protocol = IPPROTO_IP;

		//opt_mreq.mcast_group=MultiSockAddr.sin_addr.s_addr;
        mreq.imr_multiaddr.s_addr = MultiSockAddr.sin_addr.s_addr;

//we create two sockets. One for the reception and one to reply
		int sock_rcv = socket(addr_family, SOCK_DGRAM, ip_protocol);
		if (sock_rcv < 0) {
            ESP_LOGE(TAG_UDP, "Unable to create UDP receive socket: errno %d", errno);
            break;
        }
		int sock_send = socket(addr_family, SOCK_DGRAM, ip_protocol); //FIXME: deuxieme socket pour repondre car la structure de l adresse beug dans la fonction sento(), a explorer car cela fonctionne quand on utilise seulement ESP IDF et non ESP ADF.
		if (sock_send < 0) {
            ESP_LOGE(TAG_UDP, "Unable to create UDP send socket: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG_UDP, "Socket UDP created");

		setsockopt(sock_rcv,SOL_SOCKET,SO_REUSEADDR, &optval, sizeof(optval));


        int err = bind(sock_rcv, (struct sockaddr *)&MultiSockAddr, sizeof(MultiSockAddr));
		if (err < 0) {
            ESP_LOGE(TAG_UDP, "Receiv socket unable to bind: errno %d", errno);
        }
		err = bind(sock_send, (struct sockaddr *)&RespSockAddr, sizeof(RespSockAddr));
        if (err < 0) {
            ESP_LOGE(TAG_UDP, "Send socket unable to bind: errno %d", errno);
        }
        ESP_LOGI(TAG_UDP, "Socket UDP binded");

		//Join the IGMP server
		setsockopt(sock_rcv,IPPROTO_IP,IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq));

        while (1) {

                struct sockaddr_in6 sourceAddr; // Large enough for both IPv4 or IPv6

            socklen_t socklen = sizeof(sourceAddr);

            int len = recvfrom(sock_rcv, rx_buffer, sizeof(rx_buffer) - 1, 0, (struct sockaddr *)&sourceAddr, &socklen); //expecting to receiv the query from inlet, need to add a decode function to reply

            if (len < 0) { // Error occured during receiving
                ESP_LOGE(TAG_UDP, "recvfrom failed: errno %d", errno);
                break;
            }

			else { // Data received
			   rx_buffer[len]=0; //ensures that the received message can be processed as a string
				if(decode_shortinfo_query(rx_buffer, len, query_str, &udp_port, query_id)){
                    ESP_LOGI(TAG_UDP, "shortinfo received");
                    //Build the reply messsage : query_id + \r\n + xml short_info
					//create_xml_file(&lsl_audio_info,lsl_shortinfo_xml, XML_FILE_SIZE);
					strcpy(discovery_str,query_id); //query_id = 16520821047081189859
					strcat(discovery_str,"\r\n");
					strcat(discovery_str,lsl_shortinfo_xml);

					sourceAddr.sin6_port = htons(udp_port); //
					//reply to the query by sending the xml info.
					int err = sendto(sock_send, discovery_str, strlen(discovery_str), 0, (struct sockaddr *)&sourceAddr, socklen);
					if (err < 0) {
						ESP_LOGE(TAG_UDP, "Error occured during sending: errno %d", errno);
						break;

					}
				}
		}

    }

    vTaskDelete(NULL);
}

}

/**
 * @brief Tâche pour le flux de données.
 *
 * La fonction `stream_data_task` est une tâche qui gère le flux de données à envoyer sur le socket spécifié. Elle reçoit des échantillons à
 * partir de la queue `queue1`, construit le tampon de données LSL et l'envoie sur le socket. Le flux de données est envoyé sous forme de blocs
 * de taille `nb_read`, avec chaque bloc contenant `NB_SAMPLE` échantillons. Les échantillons sont soit générés à partir d'une simulation de
 * sinus (`lsl_sinus_simulation`), soit reçus à partir de `rx_queue` si la macro `LSL_FOR_B3` est définie.
 *
 * @param data Pointeur vers le socket associé à cette tâche.
 */
void stream_data_task(void * data){


	ESP_LOGI(TAG_STREAM_DATA,"STREAM DATA TASK BEGIN");




    int sock=*((int*)data);
    int NB_SAMPLE = 2;


    int sample = (2*LSL_NB_CHANNEL)+9;
    const size_t nb_read = sample* NB_SAMPLE ;
	double time_acq;
    char sample_buffer[nb_read];
	int16_t lsl_sinus_simulation[LSL_NB_CHANNEL];
	uint16_t sensors_data[LSL_NB_CHANNEL];
	char format = define_format(LSL_DATA_SIZE);	// Format LSL sur 2 octects
	uint16_t rx_queue[2*LSL_NB_CHANNEL];
	unsigned long int sincpt = 0;
	int freq = 100;
	int offset_b = 0;

	 for(;;) {


		 sincpt++;


		for (int j = 0; j < NB_SAMPLE; j++) {

			xQueueReceive(queue1, &(rx_queue), (TickType_t) 1);

			if (j == 0) {
				time_acq = esp_timer_get_time() / 1000000.0;
			} else {
				time_acq = time_acq + 0.005;
			}


			for (int w = 0; w < LSL_NB_CHANNEL; w++) {

				#ifdef LSL_FOR_SIMULATION
					lsl_sinus_simulation[w] = sinus_16bits(sincpt, freq * w) /200;  // SIGNAL GENERE POUR SIMULATION LSL
				#endif

				#ifdef LSL_FOR_B3
					sensors_data[w] = rx_queue[w + (j * 7)];
				#endif
			}


           // CONSTRUCTION DU BUFFER DE DONNEE LSL A ENVOYER

			memcpy(&sample_buffer[offset_b],&format,1);
			memcpy(&sample_buffer[offset_b+1],&time_acq,8);

			for (int t=0;t<LSL_NB_CHANNEL;t++){
				#ifdef LSL_FOR_SIMULATION
					memcpy(&sample_buffer[offset_b+9+(t*2)] ,&lsl_sinus_simulation[t],2);
				#endif

					#ifdef LSL_FOR_B3
					memcpy(&sample_buffer[offset_b+9+(t*2)] ,&sensors_data[t],2);
					#endif
			}


			offset_b+=sample;
		}
		 #ifdef ACTIVATE_PULL_REQUEST
		 if (pull_flag) { send(sock,sample_buffer,nb_read,0); }
		 #else
		 send(sock,sample_buffer,nb_read,0);
		 #endif


		offset_b = 0;
	 }
    vTaskDelete(NULL);
}


/**
 * @brief Tâche pour gérer les connexions de socket et envoyer les données de streaming.
 *
 * La fonction `handel_socket_task` est une tâche qui gère les connexions de socket et envoie les données de streaming en réponse aux requêtes
 * reçues. Elle reçoit les requêtes sur un socket donné, puis utilise les fonctions `decode_streamfeed_query` et `decode_fullinfo_query` pour
 * analyser les requêtes. Selon le type de requête, elle envoie les données appropriées en réponse.
 *
 * @param data Pointeur vers le socket associé à cette tâche.
 */
void handel_socket_task(void *data){

	int sock=*((int*)data);
	char rx_buffer[128];
	char tx_buffer[500];

	char stream_on=0;
	TaskHandle_t x_stream_data_handle;

	while (1) {

        int len = recv(sock, rx_buffer, sizeof(rx_buffer) - 1, 0);

        if (len < 0) { // Error occured during receiving
            ESP_LOGE(TAG_HANDEL_SOCKET, "recv failed : errno %d", errno);
            break;
        }
        // Connection closed
        else if (len == 0) {
            ESP_LOGI(TAG_HANDEL_SOCKET, "Connection closed");
            break;
        }
        // streamfeed query received
        else{
			rx_buffer[len] = 0; //ensures that the received message can be processed as a string

            if(decode_streamfeed_query(rx_buffer, &lsl_audio_info))
            {

				strcpy(tx_buffer,"LSL/");
				strcat(tx_buffer,LSL_VERSION);
				strcat(tx_buffer, " 200 OK\r\n"); // 200 for ok. Don't forget the space before 200
				strcat(tx_buffer,"UID: "); //Don't forget the space after the :
				strcat(tx_buffer,LSL_UID);
				strcat(tx_buffer,DEVICE_ID);
				strcat(tx_buffer,"\r\nByte-Order: ");
				strcat(tx_buffer,"1234");
				strcat(tx_buffer,"\r\nSuppress-Subnormals: ");
				strcat(tx_buffer, "0");
				strcat(tx_buffer,"\r\nData-Protocol-Version :");
				strcat(tx_buffer,LSL_VERSION);
				strcat(tx_buffer,"\r\n\r\n");
				//create 2 samples for tests. LabRecorder requiert 4 for the 1st sample and 2 for the 2nd sample as offset value.
				lsl_sample_t sample_test_4=test_sample(4,LSL_DATA_SIZE);
				lsl_sample_t sample_test_2=test_sample(2,LSL_DATA_SIZE);

				int index=strlen(tx_buffer);
				memcpy(&tx_buffer[index],&sample_test_4.format,sizeof(sample_test_4.format));
				index+=sizeof(sample_test_4.format);
				memcpy(&tx_buffer[index],&sample_test_4.timestamp,sizeof(sample_test_4.timestamp));
				index+=sizeof(sample_test_4.timestamp);
				memcpy(&tx_buffer[index],&sample_test_4.data,sizeof(sample_test_4.data));
				index+=sizeof(sample_test_2.data);
				memcpy(&tx_buffer[index],&sample_test_2.format,sizeof(sample_test_2.format));
				index+=sizeof(sample_test_2.format);
				memcpy(&tx_buffer[index],&sample_test_2.timestamp,sizeof(sample_test_2.timestamp));
				index+=sizeof(sample_test_2.timestamp);
				memcpy(&tx_buffer[index],&sample_test_2.data,sizeof(sample_test_2.data));
				index+=sizeof(sample_test_2.data);

				ESP_LOGI(TAG_HANDEL_SOCKET, "On Stream Feed");

				int err = send(sock,tx_buffer,index , 0);


			    //Start the data stream
                xTaskCreate(&stream_data_task,"data_stream",4096,(void*)&sock,23,&x_stream_data_handle);
                stream_on=1;
			}

			else if(decode_fullinfo_query(rx_buffer))
			{
                ESP_LOGI(TAG_HANDEL_SOCKET,"Reply full info");
                ESP_LOGI( TAG_HANDEL_SOCKET, "%s", rx_buffer );
	            esp_log_buffer_char(TAG_HANDEL_SOCKET, rx_buffer,400);
	            esp_log_buffer_hex(TAG_HANDEL_SOCKET, rx_buffer,400);

				int err = send(sock,lsl_fullinfo_xml,strlen(lsl_fullinfo_xml) , 0);

				if (err < 0) {
					ESP_LOGE(TAG_HANDEL_SOCKET, "Error occured during sending: errno %d", errno);
					break;
				}
				//we need to close this socket to start the acquisition with LabStreamLayer
				shutdown(sock, 0);
				close(sock);
			}
		}
	}

    if (sock != -1) {
		if(stream_on==1){

            //vTaskDelete(x_stream_data_handle);
            vTaskDelete(stream_data_task);
			ESP_LOGE("handel_socket", "Shutting down stream task");

			vTaskDelete(rx_task);
			ESP_LOGE("handel_socket", "Shutting down i2s task");

			stream_on = 0;
		}
        close(sock);
    }
	vTaskDelete(NULL);
}


/**
 * @brief Tâche pour le serveur TCP.
 *
 * La fonction `tcp_server_task` est une tâche qui gère les connexions TCP pour le serveur de données LSL (LabStreamingLayer).
 * Elle accepte les connexions TCP sur le port spécifié (`LSL_DATA_PORT`) et crée une nouvelle tâche pour gérer chaque connexion entrante.
 *
 * @param pvParam Paramètres de la tâche (non utilisés ici).
 */
void tcp_server_task(void *pvParam){

    ESP_LOGI(TAG_TCP,"tcp_server_task task started \n");
    char addr_str[128];
    int addr_family;
    int ip_protocol;

    while (1) {

#ifdef CONFIG_IPV4
        struct sockaddr_in destAddr;
        destAddr.sin_addr.s_addr = htonl(INADDR_ANY); //accept any IP address
        destAddr.sin_family = AF_INET; //IP V4
        destAddr.sin_port = htons(LSL_DATA_PORT);
        addr_family = AF_INET;
        ip_protocol = IPPROTO_IP;
        inet_ntoa_r(destAddr.sin_addr, addr_str, sizeof(addr_str) - 1);
#else // IPV6
        struct sockaddr_in6 destAddr;
        bzero(&destAddr.sin6_addr.un, sizeof(destAddr.sin6_addr.un));
        destAddr.sin6_family = AF_INET6;
        destAddr.sin6_port = htons(LSL_DATA_PORT);
        addr_family = AF_INET6;
        ip_protocol = IPPROTO_IPV6;
        inet6_ntoa_r(destAddr.sin6_addr, addr_str, sizeof(addr_str) - 1);
#endif

        int listen_sock = socket(addr_family, SOCK_STREAM, ip_protocol);
        if (listen_sock < 0) {
            ESP_LOGE(TAG_TCP, "Unable to create socket: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG_TCP, "Socket created");

        int err = bind(listen_sock, (struct sockaddr *)&destAddr, sizeof(destAddr));
        if (err != 0) {
            ESP_LOGE(TAG_TCP, "Socket unable to bind: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG_TCP, "Socket binded");

        err = listen(listen_sock, 2); //accept 2 simultaneous connections.
        if (err != 0) {
            ESP_LOGE(TAG_TCP, "Error occured during listen: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG_TCP, "Socket listening");

        struct sockaddr_in6 sourceAddr; // Large enough for both IPv4 or IPv6 and there is 2 TCP connections so we need 2 sockets
		uint addrLen = sizeof(sourceAddr);
        while(1){
			int sock = accept(listen_sock, (struct sockaddr *)&sourceAddr, &addrLen);
			if (sock < 0) {
				ESP_LOGE(TAG_TCP, "Unable to accept connection: errno %d", errno);
				break;
			}

			ESP_LOGI(TAG_TCP, "Socket accepted");
			xTaskCreate(handel_socket_task, "handel_socket", 4096, (void*)&sock, 5, NULL);
		}


    }
    vTaskDelete(NULL);
}

/**
 * @brief Tâche pour la réception de données UART.
 *
 * La fonction `rx_task` est une tâche qui gère la réception de données UART à partir de l'UART numéro 1. Elle lit les données reçues
 * dans le tampon `data_RX`, puis les divise en 14 échantillons `tx_queue` de 2 octets chacun. Ces échantillons sont ensuite envoyés dans
 * la queue `queue1` pour être traités par la tâche `stream_data_task`. La fonction continue de lire en boucle les données UART tant que
 * des données sont disponibles ou qu'un délai de 1 milliseconde est respecté entre les lectures.
 *
 * @param arg Pointeur vers les arguments de la tâche (non utilisé dans cette implémentation).
 */
void rx_task(void *arg)
{
    ESP_LOGI(TAG_RX,"Trying to receive UART");
    esp_log_level_set(TAG_RX, ESP_LOG_INFO);
    data_RX = (uint8_t*) malloc(RX_BUF_SIZE+1);

    uint16_t tx_queue[14];
    queue1 = xQueueCreate(14,sizeof(tx_queue));
    // Ajouter read byte until 'temps long'
    double time_acq2 = 0;

    while (1) {
        const int rxBytes = uart_read_bytes(UART_NUM_1, data_RX, RX_BUF_SIZE,(TickType_t )1);
            //ESP_LOGI(RX_TASK_TAG, "Read bytes: '%s'", rx_queue);
            //ESP_LOG_BUFFER_HEXDUMP(RX_TASK_TAG, data_RX, rx_queue, ESP_LOG_INFO);
        //Check Timeout !!
        if (rxBytes > 0) {

            data_RX[rxBytes] = 0;

        // Premiere acquisitions des donnÃ©es
            tx_queue[0] = (data_RX[0]<<8)   | data_RX[1];
            tx_queue[1] = (data_RX[2]<<8)   | data_RX[3];
            tx_queue[2] = (data_RX[4]<<8)   | data_RX[5];
            tx_queue[3] = (data_RX[6]<<8)   | data_RX[7];
            tx_queue[4] = (data_RX[8]<<8)   | data_RX[9];
            tx_queue[5] = (data_RX[10]<<8)  | data_RX[11];
            tx_queue[6] = (data_RX[12]<<8)  | data_RX[13];
        // Deuxieme acquisitions des donnÃ©es
            tx_queue[7]  = (data_RX[14]<<8) | data_RX[15];
            tx_queue[8]  = (data_RX[16]<<8) | data_RX[17];
            tx_queue[9]  = (data_RX[18]<<8) | data_RX[19];
            tx_queue[10] = (data_RX[20]<<8) | data_RX[21];
            tx_queue[11] = (data_RX[22]<<8) | data_RX[23];
            tx_queue[12] = (data_RX[24]<<8) | data_RX[25];
            tx_queue[13] = (data_RX[26]<<8) | data_RX[27];

           // ESP_LOGI(RX_TASK_TAG, "Lecture TOTO: '%d'|| '%d' = %d",d1,d2,tx_queue[0]);
           xQueueSend(queue1, (void*)tx_queue , 0); // Envoies le buffer tx_queue() -> Dans la Queue()
        }

        else if (rxBytes == 0)
        {
           int nothing = 0;
            //ESP_LOGI(RX_TASK_TAG, "Serial Timeout");
        }
        //Send an item
        vTaskDelay(1);
    }
    free(data_RX);
    vTaskDelete(NULL);
}






