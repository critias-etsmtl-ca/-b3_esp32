#include "main.h"

//static esp_adc_cal_characteristics_t adc1_chars;
//static const int RX_BUF_SIZE = 2800;
uint8_t* data_RX;
uint16_t toto3 = 0 ;

/*------- FreeRTOS event group to signal when we are connected -------*/
float buffer[0] ;


/*------------ Config ---------------------*/

static const char *TAG="MAIN";

/*------------ Config LSL_Info -----------*/
extern lsl_info_t lsl_info;
extern lsl_channel_info_t lsl_channel_1;
extern lsl_channel_info_t lsl_channel_2;
extern lsl_channel_info_t lsl_channel_3;
extern lsl_channel_info_t lsl_channel_4;
extern lsl_channel_info_t lsl_channel_5;
extern lsl_channel_info_t lsl_channel_6;
extern lsl_channel_info_t lsl_channel_7;

extern char lsl_shortinfo_xml[_XML_FILE_SIZE];
extern char lsl_fullinfo_xml[_XML_FILE_SIZE*2];

// Définir les informations du flux LSL

int channel_count = 1;
double nominal_srate = 1000.0;



/* -------------------------------------------------------------------------------*/
void app_main()
{

	    esp_err_t ret = nvs_flash_init();
	    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
	    {
	      ESP_ERROR_CHECK(nvs_flash_erase());
	      ret = nvs_flash_init();
	    }
	    ESP_ERROR_CHECK(ret);
	    ESP_LOGI(TAG, "ESP_WIFI_MODE_STA");

	    wifi_init_sta();

		lsl_info_constructor(&lsl_info);

		lsl_channel_info_constructor(&lsl_channel_1,LSL_CHANNEL_LABEL_1,LSL_CHANNEL_TYPE_1,LSL_CHANNEL_UNIT_1);
		lsl_channel_info_constructor(&lsl_channel_2,LSL_CHANNEL_LABEL_2,LSL_CHANNEL_TYPE_2,LSL_CHANNEL_UNIT_2);
		lsl_channel_info_constructor(&lsl_channel_3,LSL_CHANNEL_LABEL_3,LSL_CHANNEL_TYPE_3,LSL_CHANNEL_UNIT_3);
		lsl_channel_info_constructor(&lsl_channel_4,LSL_CHANNEL_LABEL_4,LSL_CHANNEL_TYPE_4,LSL_CHANNEL_UNIT_4);
		lsl_channel_info_constructor(&lsl_channel_5,LSL_CHANNEL_LABEL_5,LSL_CHANNEL_TYPE_5,LSL_CHANNEL_UNIT_5);
		lsl_channel_info_constructor(&lsl_channel_6,LSL_CHANNEL_LABEL_6,LSL_CHANNEL_TYPE_6,LSL_CHANNEL_UNIT_6);
		lsl_channel_info_constructor(&lsl_channel_7,LSL_CHANNEL_LABEL_7,LSL_CHANNEL_TYPE_7,LSL_CHANNEL_UNIT_7);



	    create_xml_file(&lsl_info,lsl_shortinfo_xml, _XML_FILE_SIZE);


	    create_xml_fullinfo_file(&lsl_info,
	    		&lsl_channel_1,
				&lsl_channel_2,
				&lsl_channel_3,
				&lsl_channel_4,
				&lsl_channel_5,
				&lsl_channel_6,
				&lsl_channel_7,
				lsl_fullinfo_xml, _XML_FILE_SIZE*2);

		/*------ Creation des taches UDP,TCP et TIME_SYNC ----------*/
		xTaskCreatePinnedToCore(&udp_server_task, "udp_server", 4096, NULL, 5, NULL,0);	//Start UDP server  &x_udp_discovery
		xTaskCreatePinnedToCore(&tcp_server_task,"tcp_server_task",4096,NULL,5,NULL,0);
		xTaskCreatePinnedToCore(&time_sync_task, "time_sync", 4096, NULL, 23, NULL,1); 	//Start Synchronization
		/*------ Creation des taches UDP,TCP et TIME_SYNC ----------*/

		vTaskDelete(NULL);


}

