#include <stdio.h>
#include "esp_http_server.h"

/* Endpoint pour la requête spécifique */
#define PULL_REQUEST_ENDPOINT "/pull-request"

#define PULL_STOP_REQUEST_ENDPOINT "/pull-stop"



httpd_handle_t start_webserver(void);

void stop_webserver(httpd_handle_t server);
