#include "main.h"

//static esp_adc_cal_characteristics_t adc1_chars;
//static const int RX_BUF_SIZE = 2800;
uint8_t* data_RX;
uint16_t toto3 = 0 ;

QueueHandle_t queue1;

#define SERVER_IP "192.168.0.100"
#define SERVER_PORT 16572

/*------- FreeRTOS event group to signal when we are connected -------*/
float buffer[0] ;
EventGroupHandle_t s_wifi_event_group;
static int s_retry_num = 0;

/*------------ Config ---------------------*/

static const char *TAG="Station_WiFi";

int time_sync_sock;
char *ip;
char *ip6;




/*------------ Config LSL_Info -----------*/

lsl_info_t lsl_audio_info;
lsl_channel_info_t lsl_audio_channel_1;
lsl_channel_info_t lsl_audio_channel_2;
char lsl_shortinfo_xml[_XML_FILE_SIZE];
char lsl_fullinfo_xml[_XML_FILE_SIZE*2];


// Définir les informations du flux LSL

int channel_count = 1;
double nominal_srate = 1000.0;



static void event_handler(void* arg, esp_event_base_t event_base,int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)
    {
        esp_wifi_connect();
    }
    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        if (s_retry_num < _ESP_MAXIMUM_RETRY)
        {
            esp_wifi_connect();
            s_retry_num++;
            ESP_LOGI(TAG, "retry to connect to the AP");
        }
        else
        {
            xEventGroupSetBits(s_wifi_event_group, _WIFI_FAIL_BIT);
            ESP_LOGI(TAG,"connect to the AP fail"); // ||
        }
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG, "got ip:" IPSTR, IP2STR(&event->ip_info.ip));
        ip = IPSTR;
        s_retry_num = 0;
        xEventGroupSetBits(s_wifi_event_group, _WIFI_CONNECTED_BIT);
    }
}


void wifi_init_sta(void)
{
    s_wifi_event_group = xEventGroupCreate();

    ESP_ERROR_CHECK(esp_netif_init());

    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    esp_event_handler_instance_t instance_any_id;
    esp_event_handler_instance_t instance_got_ip;

    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT,
                                                        ESP_EVENT_ANY_ID,
                                                        &event_handler,
                                                        NULL,
                                                        &instance_any_id));

    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT,
                                                        IP_EVENT_STA_GOT_IP,
                                                        &event_handler,
                                                        NULL,
                                                        &instance_got_ip));

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = _ESP_WIFI_SSID,
            .password = _ESP_WIFI_PASS,
            /* Setting a password implies station will connect to all security modes including WEP/WPA.
             * However these modes are deprecated and not advisable to be used. Incase your Access point
             * doesn't support WPA2, these mode can be enabled by commenting below line */
        //.threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };


    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA) );
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config) );
    ESP_ERROR_CHECK(esp_wifi_start() );

    ESP_LOGI(TAG, "wifi_init_sta finished.");

    /* Waiting until either the connection is established (WIFI_CONNECTED_BIT) or connection failed for the maximum
     * number of re-tries (WIFI_FAIL_BIT). The bits are set by event_handler() (see above) */
    EventBits_t bits = xEventGroupWaitBits(s_wifi_event_group,
            _WIFI_CONNECTED_BIT | _WIFI_FAIL_BIT,
            pdFALSE,
            pdFALSE,
            portMAX_DELAY);

    /* xEventGroupWaitBits() returns the bits before the call returned, hence we can test which event actually
     * happened. */

    if (bits & _WIFI_CONNECTED_BIT)
    {
        ESP_LOGI(TAG, "connected to ap SSID:%s password:%s", _ESP_WIFI_SSID, _ESP_WIFI_PASS);
    }
    else if (bits & _WIFI_FAIL_BIT)
    {
        ESP_LOGI(TAG, "Failed to connect to SSID:%s, password:%s",_ESP_WIFI_SSID, _ESP_WIFI_PASS);
    }
    else
    {
        ESP_LOGE(TAG, "UNEXPECTED EVENT");
    }

    /* The event will not be processed after unregister */
    ESP_ERROR_CHECK(esp_event_handler_instance_unregister(IP_EVENT, IP_EVENT_STA_GOT_IP, instance_got_ip));
    ESP_ERROR_CHECK(esp_event_handler_instance_unregister(WIFI_EVENT, ESP_EVENT_ANY_ID, instance_any_id));
    vEventGroupDelete(s_wifi_event_group);
}



static void time_sync_task(void *pvParam){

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

		if (time_sync_sock < 0) {	 ESP_LOGE("time_sync", "Unable to create socket: errno %d", errno); 	break;	}
        ESP_LOGI("time_sync", "Socket Time sync created");

		int err = bind(time_sync_sock, (struct sockaddr *)&RespSockAddr, sizeof(RespSockAddr));

        if (err < 0) {	ESP_LOGE("time_sync", "Socket unable to bind: errno %d", errno); }

        ESP_LOGI("time_sync", "Socket Time sync binded");
		struct sockaddr_in sourceAddr; // Large enough for both IPv4 or IPv6
        socklen_t socklen = sizeof(sourceAddr);
		int len;

        while (1)
        {
            len = recvfrom(time_sync_sock, rx_buffer, sizeof(rx_buffer) - 1, 0, (struct sockaddr *)&sourceAddr, &socklen); //expecting to receiv the query from inlet, need to add a decode function to reply
			receipt_timestamp=esp_timer_get_time()/1000000.0; //get time in seconde
            // Error occured during receiving
            if (len < 0)
            {
                ESP_LOGE("time_sync", "recvfrom failed: errno %d", errno);
                break;
            }
            // Data received
            else
            {
				 if(timedata_responder(rx_buffer,tx_buffer,receipt_timestamp))
				 {
					int err = sendto(time_sync_sock, tx_buffer, strlen(tx_buffer), 0, (struct sockaddr *)&sourceAddr, sizeof(sourceAddr));
					if (err < 0)
					{
						ESP_LOGE("time_sync", "Error occured during sending: errno %d", errno);
						break;
					}
				}
			}
        }


    }

    vTaskDelete(NULL);

}
static void udp_server_task(void *pvParameters){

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
            ESP_LOGE(TAG, "Unable to create UDP receive socket: errno %d", errno);
            break;
        }
		int sock_send = socket(addr_family, SOCK_DGRAM, ip_protocol); //FIXME: deuxieme socket pour repondre car la structure de l adresse beug dans la fonction sento(), a explorer car cela fonctionne quand on utilise seulement ESP IDF et non ESP ADF.
		if (sock_send < 0) {
            ESP_LOGE(TAG, "Unable to create UDP send socket: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG, "Socket UDP created");

		setsockopt(sock_rcv,SOL_SOCKET,SO_REUSEADDR, &optval, sizeof(optval));


        int err = bind(sock_rcv, (struct sockaddr *)&MultiSockAddr, sizeof(MultiSockAddr));
		if (err < 0) {
            ESP_LOGE(TAG, "Receiv socket unable to bind: errno %d", errno);
        }
		err = bind(sock_send, (struct sockaddr *)&RespSockAddr, sizeof(RespSockAddr));
        if (err < 0) {
            ESP_LOGE(TAG, "Send socket unable to bind: errno %d", errno);
        }
        ESP_LOGI(TAG, "Socket UDP binded");

		//Join the IGMP server
		setsockopt(sock_rcv,IPPROTO_IP,IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq));

        while (1) {

                struct sockaddr_in6 sourceAddr; // Large enough for both IPv4 or IPv6

            socklen_t socklen = sizeof(sourceAddr);

            int len = recvfrom(sock_rcv, rx_buffer, sizeof(rx_buffer) - 1, 0, (struct sockaddr *)&sourceAddr, &socklen); //expecting to receiv the query from inlet, need to add a decode function to reply

            if (len < 0) { // Error occured during receiving
                ESP_LOGE(TAG, "recvfrom failed: errno %d", errno);
                break;
            }

			else { // Data received
			   rx_buffer[len]=0; //ensures that the received message can be processed as a string
				if(decode_shortinfo_query(rx_buffer, len, query_str, &udp_port, query_id)){
                    ESP_LOGI(TAG, "shortinfo received");
                    //Build the reply messsage : query_id + \r\n + xml short_info
					//create_xml_file(&lsl_audio_info,lsl_shortinfo_xml, XML_FILE_SIZE);
					strcpy(discovery_str,query_id); //query_id = 16520821047081189859
					strcat(discovery_str,"\r\n");
					strcat(discovery_str,lsl_shortinfo_xml);

					sourceAddr.sin6_port = htons(udp_port); //
					//reply to the query by sending the xml info.
					int err = sendto(sock_send, discovery_str, strlen(discovery_str), 0, (struct sockaddr *)&sourceAddr, socklen);
					if (err < 0) {
						ESP_LOGE("UDP Discovery", "Error occured during sending: errno %d", errno);
						break;

					}
				}

		}

    }

    vTaskDelete(NULL);
}

}


void stream_data_task(void * data){ //task creat and delete by the socket connection

    int sock=*((int*)data);

    int NBSIN = LSL_NB_CHANNEL;
    const size_t nb_read = (2*NBSIN)+9;  	// Le chiffre doit Ãªtre Ã©gale Ã  la lenght de sample_buffer
	double time_acq;
    char sample_buffer[(2*NBSIN)+9];   		// Taille du buffer depend du nombre de channel qu'on a
	int16_t audio_data[8];     		// Taille du buffer depend du nombre de channel qu'on a
	char format = define_format(2);	//define_format(I2S_NB_BITS/8); // Format de la donnÃ©e info LSL
	int i=0,j=0;
	float test = 0.1;
	unsigned long int sincpt = 0;
	ESP_LOGE( TAG, "A");
	int16_t SIN[NBSIN];
	int sample = 10000;
	int freq = 10;

	 for(;;) {

		 sincpt++;
		 test+=0.1;


		 for(int w = 0;w<NBSIN;w++)
		 {
			 int mult;
			 if(w==0) mult = 1; else mult = (2*w);

			 SIN[w]= ((int16_t) (sin(2 * M_PI * sincpt * freq *mult / sample) * 32767));

			 audio_data[w] = SIN[w];
		 }
		 /*
		 A = ((int16_t) (sin(2 * M_PI * sincpt * freq / sample) * 32768));
		 B = ((int16_t) (sin(2 * M_PI * sincpt * freq*2 / sample) * 32768));
		 C = ((int16_t) (sin(2 * M_PI * sincpt * freq*4 / sample) * 32768));
		 D = ((int16_t) (sin(2 * M_PI * sincpt * freq*8 / sample) * 32768));
		 E = ((int16_t) (sin(2 * M_PI * sincpt * freq*16 / sample) * 32768));
		 F = ((int16_t) (sin(2 * M_PI * sincpt * freq*32 / sample) * 32768));
		 G = ((int16_t) (sin(2 * M_PI * sincpt * freq*64 / sample) * 32768));
		 H = ((int16_t) (sin(2 * M_PI * sincpt * freq*128 / sample) * 32768));
		// I = ((int16_t) (sin(2 * M_PI * sincpt * freq / sample) * 32768));



		 	// Capteurs 1 : Channel 1
         audio_data[1] = B; 	// Capteurs 1 : Channel 1
         audio_data[2] = C;  // Capteurs 2 : Channel 2
         audio_data[3] = D; 	// Capteurs 3 : Channel 3
         audio_data[4] = E; // Capteurs 4 : Channel 4
         audio_data[5] = F; // Capteurs 5 : Channel 5
         audio_data[6] = G; // Capteurs 6 : Channel 6
         audio_data[7] = H; // Capteurs 7 : Channel 7
*/

		for(i=0;i<2;i++) {

           // Attention : Fonctionne en Uint16_t mais si problÃ©me a voir s'il faut pas retourner en char comme fait au dÃ©part.
           if(i==0)
           {
            time_acq = esp_timer_get_time()/1000000.0;
           }

           if(i==1)
           {
            time_acq = time_acq+0.005 ;
           }

		}
        //CONSTRUCTION DU BUFFER DE DONNEE LSL A ENVOYER
		memcpy(&sample_buffer[j],&format,1);
		memcpy(&sample_buffer[j+1],&time_acq,8);

		for (int t=0;t<NBSIN;t++)
		{
			memcpy(&sample_buffer[j+9+(t*2)] ,&audio_data[t],2);
		}


      //  memcpy(&sample_buffer[j+23],&audio_data[0],2);

		//j+=23; // A changer pour plus de channel

		//ESP_LOGI( TAG, "%s", sample_buffer );
        send(sock,sample_buffer,nb_read,0);

        j=0;
	 }
    vTaskDelete(NULL);
}



void init(void)
{


}


static void handel_socket_task(void *data){

	int sock=*((int*)data);
	char rx_buffer[128];
	char tx_buffer[500];

	char stream_on=0;
	TaskHandle_t x_stream_data_handle;
	//TaskHandle_t x_i2s_acq_handle;

	while (1) {

        int len = recv(sock, rx_buffer, sizeof(rx_buffer) - 1, 0);

        if (len < 0) { // Error occured during receiving
            ESP_LOGE("handel_socket", "recv failed : errno %d", errno);
            break;
        }
        // Connection closed
        else if (len == 0) {
            ESP_LOGI("handel_socket", "Connection closed");
            break;
        }
        // streamfeed query received
        else{


			rx_buffer[len] = 0; ////ensures that the received message can be processed as a string

            if(decode_streamfeed_query(rx_buffer, &lsl_audio_info)){
              	ESP_LOGE( TAG, "1");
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
				ESP_LOGE( TAG, "2");
				//create 2 samples for tests. LabRecorder requiert 4 for the 1st sample and 2 for the 2nd sample as offset value.
				lsl_sample_t sample_test_4=test_sample(4,LSL_DATA_SIZE);
				lsl_sample_t sample_test_2=test_sample(2,LSL_DATA_SIZE);

				ESP_LOGE( TAG, "3");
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

				ESP_LOGI(TAG, "On Stream Feed");

			  	ESP_LOGE( TAG, "4");

                int err = send(sock,tx_buffer,index , 0);

                ESP_LOGE( TAG, "5");

                if (err < 0) {
					ESP_LOGE(TAG, "Error occured during sending: errno %d", errno);
					break;
				}

			    //Start the data stream
                ESP_LOGE( TAG, "6");

                xTaskCreate(&stream_data_task,"data_stream",4096,(void*)&sock,23,&x_stream_data_handle);
                ESP_LOGE( TAG, "7");
                stream_on=1;
			}

			else if(decode_fullinfo_query(rx_buffer))
			{
                ESP_LOGI(TAG,"Reply full info");
                ESP_LOGI( TAG, "%s", rx_buffer );
                ESP_LOGE( TAG, "TEST1");
	            esp_log_buffer_char(TAG, rx_buffer,400);
	            ESP_LOGE( TAG, "TEST2");
	            esp_log_buffer_hex(TAG, rx_buffer,400);
	            ESP_LOGE( TAG, "TEST3");

				int err = send(sock,lsl_fullinfo_xml,strlen(lsl_fullinfo_xml) , 0);

				if (err < 0) {
					ESP_LOGE(TAG, "Error occured during sending: errno %d", errno);
					break;
				}
				//we need to close this socket to start the acquisition with LabStreamLayer

				ESP_LOGE( TAG, "TEST4");
				shutdown(sock, 0);
				close(sock);
			}
		}
	}

	ESP_LOGE( TAG, "TEST5");

    if (sock != -1) {
		if(stream_on==1){

            //vTaskDelete(x_stream_data_handle);
            vTaskDelete(stream_data_task);
			ESP_LOGE("handel_socket", "Shutting down stream task");

			stream_on = 0;
		}
        close(sock);
    }
    ESP_LOGE( TAG, "TEST8");

	vTaskDelete(NULL);
	ESP_LOGE( TAG, "TEST9");
}


/**
 * @brief Fonction principale pour le serveur TCP.
 *
 * Cette fonction crée un socket pour écouter les connexions entrantes, puis accepte les connexions
 * et crée une tâche de gestion pour chaque connexion acceptée.
 *
 * @param[in] pvParam Pointeur vers les paramètres de la tâche. Non utilisé dans cette fonction.
 * @return Aucune valeur de retour.
 */
void tcp_server(void *pvParam){

    ESP_LOGI(TAG,"tcp_server task started \n");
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
            ESP_LOGE(TAG, "Unable to create socket: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG, "Socket created");

        int err = bind(listen_sock, (struct sockaddr *)&destAddr, sizeof(destAddr));
        if (err != 0) {
            ESP_LOGE(TAG, "Socket unable to bind: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG, "Socket binded");

        err = listen(listen_sock, 2); //accept 2 simultaneous connections.
        if (err != 0) {
            ESP_LOGE(TAG, "Error occured during listen: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG, "Socket listening");

        struct sockaddr_in6 sourceAddr; // Large enough for both IPv4 or IPv6 and there is 2 TCP connections so we need 2 sockets
		uint addrLen = sizeof(sourceAddr);
        while(1){
			int sock = accept(listen_sock, (struct sockaddr *)&sourceAddr, &addrLen);
			if (sock < 0) {
				ESP_LOGE(TAG, "Unable to accept connection: errno %d", errno);
				break;
			}

			ESP_LOGI(TAG, "Socket accepted");
			xTaskCreate(handel_socket_task, "handel_socket", 4096, (void*)&sock, 5, NULL);
		}


    }
    vTaskDelete(NULL);
}




/* -------------------------------------------------------------------------------*/
void app_main()
{

	    init();
	    esp_err_t ret = nvs_flash_init();
	   // int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
	    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
	    {
	      ESP_ERROR_CHECK(nvs_flash_erase());
	      ret = nvs_flash_init();
	    }


	    ESP_ERROR_CHECK(ret);
	    ESP_LOGI(TAG, "ESP_WIFI_MODE_STA");
	    wifi_init_sta(); // Station Mode & Connection


		lsl_info_constructor(&lsl_audio_info,
							 &lsl_audio_channel_1,
							 &lsl_audio_channel_2,
							 LSL_NAME,
							 LSL_TYPE,
							 LSL_NB_CHANNEL,
							 LSL_RATE,
							 2,
							 LSL_SOURCE,
							 "1.10",
							 ip,
							 LSL_DATA_PORT,
							 LSL_SERVICE_PORT,
							 "",
							 LSL_DATA_PORT,
							 LSL_SERVICE_PORT,
							 LSL_UID,
							 LSL_SESSION,
							 LSL_HOSTNAME,
							 LSL_CHANNEL_LABEL_1,
							 LSL_CHANNEL_TYPE_1,
							 LSL_CHANNEL_UNIT_1,
							 LSL_CHANNEL_LABEL_2,
							 LSL_CHANNEL_TYPE_2,
							 LSL_CHANNEL_UNIT_2);


	    create_xml_file(&lsl_audio_info,lsl_shortinfo_xml, _XML_FILE_SIZE);
		create_xml_fullinfo_file(&lsl_audio_info,&lsl_audio_channel_1, &lsl_audio_channel_2, lsl_fullinfo_xml, _XML_FILE_SIZE*2);

		xTaskCreatePinnedToCore(&udp_server_task, "udp_server", 4096, NULL, 5, NULL,0);	//Start UDP server  &x_udp_discovery
		xTaskCreatePinnedToCore(&tcp_server,"tcp_server",4096,NULL,5,NULL,0);
		xTaskCreatePinnedToCore(&time_sync_task, "time_sync", 4096, NULL, 23, NULL,1); 	//Start Synchronization

		vTaskDelete(NULL);


}

