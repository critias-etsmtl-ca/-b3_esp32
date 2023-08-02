#include "wifi_config.h"

static int s_retry_num = 0;
char *ip;
char *ip6;

ip4_addr_t ip_address;

static const char *TAG="WIFI_CONFIG";

EventGroupHandle_t s_wifi_event_group;

/**
 * @brief Gestionnaire d'événements Wi-Fi et IP.
 *
 * La fonction `event_handler` est appelée lorsque des événements Wi-Fi et IP se produisent.
 * Elle gère les événements suivants :
 * - Lorsque la connexion Wi-Fi est établie (WIFI_EVENT_STA_START), elle tente de se connecter à l'AP en appelant `esp_wifi_connect()`.
 * - Lorsque la connexion Wi-Fi est interrompue (WIFI_EVENT_STA_DISCONNECTED), elle tente de se reconnecter à l'AP jusqu'à `_ESP_MAXIMUM_RETRY` fois.
 * - Lorsque l'adresse IP est attribuée (IP_EVENT_STA_GOT_IP), elle récupère l'adresse IP attribuée et met à jour la variable globale `ip`.
 *
 * @param arg Non utilisé dans cette implémentation.
 * @param event_base Base de l'événement (WIFI_EVENT ou IP_EVENT).
 * @param event_id Identifiant de l'événement.
 * @param event_data Données de l'événement (en fonction de l'ID de l'événement).
 */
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
        ip4_addr_copy(ip_address, event->ip_info.ip);
        char ip_str[16]; // As the format "xxx.xxx.xxx.xxx" requires 15 characters + 1 for the null terminator
        sprintf(ip_str, IPSTR, IP2STR(&ip_address));

        ESP_LOGI(TAG, "got ip: %s" ,ip_str);
        ip = ip_str;
        s_retry_num = 0;
        xEventGroupSetBits(s_wifi_event_group, _WIFI_CONNECTED_BIT);
    }
}

/**
 * @brief Initialisation du mode Station (STA) Wi-Fi.
 *
 * La fonction `wifi_init_sta` initialise le mode Station (STA) Wi-Fi.
 * Elle crée un groupe d'événements `s_wifi_event_group` pour suivre l'état de la connexion Wi-Fi.
 * Elle configure l'interface réseau Wi-Fi en mode STA et initialise la configuration Wi-Fi avec le SSID et le mot de passe fournis.
 * Elle enregistre les gestionnaires d'événements `event_handler` pour gérer les événements Wi-Fi et IP.
 * Elle démarre le module Wi-Fi en mode STA et attend jusqu'à ce que la connexion soit établie (WIFI_CONNECTED_BIT) ou qu'elle échoue (WIFI_FAIL_BIT).
 * Enfin, elle supprime les gestionnaires d'événements enregistrés et supprime le groupe d'événements.
 */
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

/**
 * @brief Récupérer l'adresse IP attribuée.
 *
 * La fonction `get_ip` retourne l'adresse IP sous forme de chaîne de caractères.
 * Elle renvoie la valeur de la variable globale `ip`, qui est mise à jour dans la fonction `event_handler` lorsque l'adresse IP est attribuée.
 *
 * @return Adresse IP sous forme de chaîne de caractères.
 */
char* get_ip(void)
{
	return ip;
}
