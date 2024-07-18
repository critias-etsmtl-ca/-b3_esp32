#include "main.h"
//static esp_adc_cal_characteristics_t adc1_chars;

uint16_t toto3 = 0;

/*------- FreeRTOS event group to signal when we are connected -------*/
float buffer[0] ;


/*------------ Config ---------------------*/

static const char *TAG="MAIN";

/*------------ Config LSL_Info -----------*/
extern lsl_info_t lsl_audio_info;
extern lsl_channel_info_t lsl_audio_channel_1;
extern lsl_channel_info_t lsl_audio_channel_2;
extern lsl_channel_info_t lsl_audio_channel_3;
extern lsl_channel_info_t lsl_audio_channel_4;
extern lsl_channel_info_t lsl_audio_channel_5;
extern lsl_channel_info_t lsl_audio_channel_6;
extern lsl_channel_info_t lsl_audio_channel_7;

extern char lsl_shortinfo_xml[_XML_FILE_SIZE];
extern char lsl_fullinfo_xml[_XML_FILE_SIZE*2];

void uart_init(void);

/**
 * @brief Initialisation de l'interface UART.
 *
 * Cette fonction configure les param�tres de communication de l'interface UART (UART_NUM_1) avec les valeurs suivantes :
 * - Baud rate : 115200
 * - Data bits : 8 bits
 * - Parity : D�sactiv�
 * - Stop bits : 1 bit
 * - Contr�le de flux mat�riel : D�sactiv�
 * - Source d'horloge : Horloge externe (XTAL)
 *
 * Elle installe ensuite le pilote UART avec une taille de tampon de r�ception de `RX_BUF_SIZE * 2` et sans gestion de l'inversion de contr�le.
 *
 * Enfin, elle configure les broches pour l'interface UART (UART_NUM_1) avec les num�ros suivants :
 * - Broche TX : GPIO 17
 * - Broche RX : GPIO 18
 * - Broche RTS : GPIO 20
 * - Broche CTS : GPIO 21
 */
void uart_init(void){
    const uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_XTAL,
    };

    uart_param_config(UART_NUM_1, &uart_config);
    uart_driver_install(UART_NUM_1, RX_BUF_SIZE * 2, 0, 0, NULL, 0);
    //uart_set_rx_timeout(UART_NUM_1, 0);
    ESP_ERROR_CHECK(uart_set_pin(UART_NUM_1, 17 , 18, 20, 21));
}


/**
 * @brief Fonction principale (main) du programme.
 *
 * Cette fonction est appel�e au d�marrage du microcontr�leur ESP32. Elle initialise l'interface UART, l'interface WiFi et la m�moire non volatile (NVS).
 * Ensuite, elle cr�e plusieurs t�ches pour g�rer les communications UDP, TCP, la synchronisation de l'heure et la r�ception des donn�es UART.
 * Elle d�marre �galement un serveur web si la macro `ACTIVATE_PULL_REQUEST` est d�finie.
 * Enfin, elle construit les fichiers XML pour les informations LSL et d�marre les t�ches correspondantes.
 *
 * Remarque : Cette fonction ne se termine jamais, car elle contient des t�ches qui s'ex�cutent en arri�re-plan.
 */
void app_main()
{
	 	uart_init();

	    esp_err_t ret = nvs_flash_init();
	    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
	    {
	      ESP_ERROR_CHECK(nvs_flash_erase());
	      ret = nvs_flash_init();
	    }
	    ESP_ERROR_CHECK(ret);
	    ESP_LOGI(TAG, "ESP_WIFI_MODE_STA");

	    wifi_init_sta();

		#ifdef ACTIVATE_PULL_REQUEST
	    start_webserver();
		#endif



		lsl_info_constructor(&lsl_audio_info,
  	    		&lsl_audio_channel_1,
  				&lsl_audio_channel_2,
  				&lsl_audio_channel_3,
  				&lsl_audio_channel_4,
  				&lsl_audio_channel_5,
  				&lsl_audio_channel_6,
  				&lsl_audio_channel_7);


	    create_xml_file(&lsl_audio_info,lsl_shortinfo_xml, _XML_FILE_SIZE);
	    create_xml_fullinfo_file(&lsl_audio_info,
	  	    		&lsl_audio_channel_1,
	  				&lsl_audio_channel_2,
	  				&lsl_audio_channel_3,
	  				&lsl_audio_channel_4,
	  				&lsl_audio_channel_5,
	  				&lsl_audio_channel_6,
	  				&lsl_audio_channel_7,
	  				lsl_fullinfo_xml, _XML_FILE_SIZE*2);


		/*************************** Creation des taches RX,UDP,TCP et TIME_SYNC *********************************************/
		xTaskCreatePinnedToCore(&udp_server_task, "udp_server", 4096, NULL, 5, NULL,0);	//Start UDP server  &x_udp_discovery
		xTaskCreatePinnedToCore(&tcp_server_task,"tcp_server_task",4096,NULL,5,NULL,0);
		xTaskCreatePinnedToCore(&time_sync_task, "time_sync", 4096, NULL, 23, NULL,1); 	//Start Synchronization
		xTaskCreatePinnedToCore(&rx_task, "rx_task", 4096, NULL, 23,NULL,0);

		/*************************** Creation des taches RX,UDP,TCP et TIME_SYNC *********************************************/

		vTaskDelete(NULL);

}

