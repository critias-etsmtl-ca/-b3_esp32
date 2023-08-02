#include "pull_request.h"
/* Gestionnaire de l'endpoint */

int pull_flag = 0;


/**
 * @brief Fonction de gestionnaire de requêtes pour démarrer le flux de données (pull request).
 *
 * Si la méthode de la requête est POST, elle envoie "Pull stream" comme réponse à la requête, met le drapeau pull_flag à 1 et renvoie ESP_OK.
 * Si la méthode de la requête n'est pas POST, elle envoie une réponse d'erreur HTTPD_405_METHOD_NOT_ALLOWED et renvoie ESP_FAIL.
 *
 * @param req Pointeur vers la structure de la requête HTTP.
 * @return ESP_OK si la requête est traitée avec succès, ESP_FAIL sinon.
 */
esp_err_t pull_request_handler(httpd_req_t *req)
{
    // Vérifier la méthode de la requête (POST, GET, etc.) si nécessaire
    if (req->method == HTTP_POST)
    {
        httpd_resp_send(req, "Pull stream", HTTPD_RESP_USE_STRLEN);
        pull_flag = 1;
        return ESP_OK;
    }

    // Si la méthode de la requête n'est pas POST, renvoyer une erreur
    httpd_resp_send_err(req, HTTPD_405_METHOD_NOT_ALLOWED, "Methode non autorisee");
    return ESP_FAIL;
}


/**
 * @brief Fonction de gestionnaire de requêtes pour arrêter le flux de données (pull stop request).
 *
 * Si la méthode de la requête est POST, elle envoie "Stop stream" comme réponse à la requête, met le drapeau pull_flag à 0 et renvoie ESP_OK.
 * Si la méthode de la requête n'est pas POST, elle envoie une réponse d'erreur HTTPD_405_METHOD_NOT_ALLOWED et renvoie ESP_FAIL.
 *
 * @param req Pointeur vers la structure de la requête HTTP.
 * @return ESP_OK si la requête est traitée avec succès, ESP_FAIL sinon.
 */
esp_err_t stop_request_handler(httpd_req_t *req)
{
    // Vérifier la méthode de la requête (POST, GET, etc.) si nécessaire
    if (req->method == HTTP_POST)
    {
        httpd_resp_send(req, "Stop stream", HTTPD_RESP_USE_STRLEN);
        pull_flag = 0;
        return ESP_OK;
    }

    // Si la méthode de la requête n'est pas POST, renvoyer une erreur
    httpd_resp_send_err(req, HTTPD_405_METHOD_NOT_ALLOWED, "Methode non autorisee");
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



/**
 * @brief Démarrage du serveur Web.
 *
 * Cette fonction initialise le serveur web HTTPD avec les configurations par défaut et enregistre les gestionnaires d'endpoints pour le démarrage et l'arrêt du flux de données.
 *
 * @return Gestionnaire de serveur HTTPD (httpd_handle_t) si le serveur est démarré avec succès, NULL sinon.
 */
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

/**
 * @brief Arrêt du serveur Web.
 *
 * Cette fonction arrête le serveur web HTTPD en utilisant le gestionnaire de serveur passé en paramètre.
 *
 * @param server Gestionnaire de serveur HTTPD (httpd_handle_t) à arrêter.
 */
void stop_webserver(httpd_handle_t server)
{
    // Arrêtez le serveur Web
    httpd_stop(server);
}

