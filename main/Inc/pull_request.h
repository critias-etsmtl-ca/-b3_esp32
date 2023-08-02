#include <stdio.h>
#include "esp_http_server.h"
#include "project_defines.h"

// ENDPOINT FOR PULL REQUEST
#define PULL_REQUEST_ENDPOINT "/pull-request"
// ENDPOINT FOR STOP PULL REQUEST
#define PULL_STOP_REQUEST_ENDPOINT "/pull-stop"



httpd_handle_t start_webserver(void);

void stop_webserver(httpd_handle_t server);
