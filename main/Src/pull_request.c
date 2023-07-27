#include "pull_request.h"
/* Gestionnaire de l'endpoint */

int pull_flag = 0;

esp_err_t pull_request_handler(httpd_req_t *req)
{
    // Vérifier la méthode de la requête (POST, GET, etc.) si nécessaire
    if (req->method == HTTP_POST)
    {
        httpd_resp_send(req, "Pull spécifique reçue et traitée.", HTTPD_RESP_USE_STRLEN);
        pull_flag = 1;
        return ESP_OK;
    }

    // Si la méthode de la requête n'est pas POST, renvoyer une erreur
    httpd_resp_send_err(req, HTTPD_405_METHOD_NOT_ALLOWED, "Méthode non autorisée");
    return ESP_FAIL;
}

esp_err_t stop_request_handler(httpd_req_t *req)
{
    // Vérifier la méthode de la requête (POST, GET, etc.) si nécessaire
    if (req->method == HTTP_POST)
    {
        httpd_resp_send(req, "Pull spécifique reçue et traitée.", HTTPD_RESP_USE_STRLEN);
        pull_flag = 0;
        return ESP_OK;
    }

    // Si la méthode de la requête n'est pas POST, renvoyer une erreur
    httpd_resp_send_err(req, HTTPD_405_METHOD_NOT_ALLOWED, "Méthode non autorisée");
    return ESP_FAIL;
}


/* Configuration du serveur Web */
httpd_uri_t pull_request_uri = {
    .uri = PULL_REQUEST_ENDPOINT,
    .method = HTTP_POST,
    .handler = pull_request_handler,
    .user_ctx = NULL
};


/* Configuration du serveur Web */
httpd_uri_t pull_stop_request_uri = {
    .uri = PULL_STOP_REQUEST_ENDPOINT,
    .method = HTTP_POST,
    .handler = stop_request_handler,
    .user_ctx = NULL
};



/* Initialisation du serveur Web */
httpd_handle_t start_webserver(void)
{
    httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();

    // Démarrez le serveur Web
    if (httpd_start(&server, &config) == ESP_OK)
    {
        // Enregistrez l'endpoint pour la requête spécifique
        httpd_register_uri_handler(server, &pull_request_uri);

        httpd_register_uri_handler(server, &pull_stop_request_uri);
    }
    return server;
}

/* Arrêt du serveur Web */
void stop_webserver(httpd_handle_t server)
{
    // Arrêtez le serveur Web
    httpd_stop(server);
}

