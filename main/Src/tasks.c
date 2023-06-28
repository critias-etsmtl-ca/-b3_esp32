#include "tasks.h"

static const char *TAG_TIME_SYNC="TIME_SYNC";
static const char *TAG_UDP="UDP_SERVER";
static const char *TAG_STREAM_DATA="STREAM_DATA";
static const char *TAG_HANDEL_SOCKET="HANDEL_SOCKET";
static const char *TAG_TCP="TCP_SERVER";

int time_sync_sock;

lsl_info_t lsl_info;


lsl_channel_info_t lsl_channel_1;
lsl_channel_info_t lsl_channel_2;
lsl_channel_info_t lsl_channel_3;
lsl_channel_info_t lsl_channel_4;
lsl_channel_info_t lsl_channel_5;
lsl_channel_info_t lsl_channel_6;
lsl_channel_info_t lsl_channel_7;

char lsl_shortinfo_xml[_XML_FILE_SIZE];
char lsl_fullinfo_xml[_XML_FILE_SIZE*2];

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
					//create_xml_file(&lsl_info,lsl_shortinfo_xml, XML_FILE_SIZE);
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


void stream_data_task(void * data){ //task creat and delete by the socket connection


	ESP_LOGI(TAG_STREAM_DATA,"STREAM DATA TASK BEGIN");


    int sock=*((int*)data);

    int NB_SAMPLE = 1;


    int sample = (2*LSL_NB_CHANNEL)+9;
    const size_t nb_read = sample* NB_SAMPLE ;
	double time_acq;
    char sample_buffer[nb_read];
	int16_t lsl_channel[LSL_NB_CHANNEL];
	char format = define_format(2);	// Format LSL sur 2 octects
	unsigned long int sincpt = 0;
	int freq = 100;
	int j=0,i=0;


	 for(;;) {

		 sincpt++;
		 for(int w = 1; w < LSL_NB_CHANNEL+1 ;w++)
		 {
			 //SIN[w-1]= sinus_16bits(sincpt,freq*mult);
			 lsl_channel[w-1] =sinus_16bits(sincpt,freq*w);
		 }

        //CONSTRUCTION DU BUFFER DE DONNEE LSL A ENVOYER
		for(i=0;i<NB_SAMPLE;i++)
		{
			time_acq = esp_timer_get_time()/1000000.0;

			memcpy(&sample_buffer[j],&format,1);
			memcpy(&sample_buffer[j+1],&time_acq,8);
			for (int t=0;t<LSL_NB_CHANNEL;t++)
			{
				memcpy(&sample_buffer[j+9+(t*2)] ,&lsl_channel[t],2);
			}
			j+=sample;
		}
		send(sock,sample_buffer,nb_read,0);

		j=0;
	 }
    vTaskDelete(NULL);
}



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

            if(decode_streamfeed_query(rx_buffer, &lsl_info))
            {

				strcpy(tx_buffer,"LSL/");
				strcat(tx_buffer,LSL_VERSION);
				strcat(tx_buffer, " 200 OK\r\n"); // 200 for ok. Don't forget the space before 200
				strcat(tx_buffer,"UID: "); //Don't forget the space after the :
				strcat(tx_buffer,LSL_UID);
				strcat(tx_buffer,"\r\nByte-Order: ");
				strcat(tx_buffer,"1234");
				strcat(tx_buffer,"\r\nSuppress-Subnormals: ");
				strcat(tx_buffer, "0");
				strcat(tx_buffer,"\r\nData-Protocol-Version :");
				strcat(tx_buffer,LSL_VERSION);
				strcat(tx_buffer,"\r\n\r\n");
				//create 2 samples for tests. LabRecorder requiert 4 for the 1st sample and 2 for the 2nd sample as offset value.

				/*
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
				index+=sizeof(sample_test_2.data);*/

				ESP_LOGI(TAG_HANDEL_SOCKET, "On Stream Feed");

				//int err = send(sock,tx_buffer,index , 0);

               /* if (err < 0) {
					ESP_LOGE(TAG_HANDEL_SOCKET, "Error occured during sending: errno %d", errno);
					break;
				}*/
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

			stream_on = 0;
		}
        close(sock);
    }
	vTaskDelete(NULL);
}


/**
 * @brief Fonction principale pour le serveur TCP.
 * Cette fonction crée un socket pour écouter les connexions entrantes, puis accepte les connexions
 * et crée une tâche de gestion pour chaque connexion acceptée.
 *
 * @param[in] pvParam Pointeur vers les paramètres de la tâche. Non utilisé dans cette fonction.
 * @return Aucune valeur de retour.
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




