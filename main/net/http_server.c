#include "esp_http_server.h"
#include "logger.h"
#include "db_engine.h"
#include <string.h>
#include <stdlib.h>

static esp_err_t put_handler(httpd_req_t *req)
{
    char buf[100];
    int len = httpd_req_recv(req, buf, sizeof(buf) - 1);

    if (len <= 0)
        return ESP_FAIL;

    buf[len] = '\0';

    uint32_t id;
    float value;

    sscanf(buf, "id=%lu&value=%f", &id, &value);

    db_put(id, value);

    httpd_resp_sendstr(req, "OK");

    LOG_INFO("HTTP PUT id=%lu value=%.2f", id, value);

    return ESP_OK;
}

static esp_err_t get_handler(httpd_req_t *req)
{
    char query[64];
    httpd_req_get_url_query_str(req, query, sizeof(query));

    uint32_t id;
    sscanf(query, "id=%lu", &id);

    db_device_t d;

    if (!db_get(id, &d))
    {
        httpd_resp_sendstr(req, "NOT FOUND");
        return ESP_OK;
    }

    char resp[100];
    sprintf(resp, "id=%lu value=%.2f", d.id, d.value);

    httpd_resp_sendstr(req, resp);

    return ESP_OK;
}

void http_server_start(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;

    httpd_start(&server, &config);

    httpd_uri_t put_uri = {
        .uri = "/put",
        .method = HTTP_POST,
        .handler = put_handler
    };

    httpd_uri_t get_uri = {
        .uri = "/get",
        .method = HTTP_GET,
        .handler = get_handler
    };

    httpd_register_uri_handler(server, &put_uri);
    httpd_register_uri_handler(server, &get_uri);

    LOG_INFO("HTTP server running");
}