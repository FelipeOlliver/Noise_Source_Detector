#include "http_uploader.h"

#include <string.h>
#include "esp_log.h"
#include "esp_http_client.h"

#define TAG "HTTP_UPLOADER"

#define SERVER_URL "http://192.168.1.177:8000/upload"
#define BOUNDARY   "----ESP32Boundary7MA4YWxkTrZu0gW"

static esp_http_client_handle_t client = NULL;

static char header_buf[512];
static char tail_buf[128];

esp_err_t http_uploader_begin(const char *event_id,
                              const char *filename,
                              size_t content_length)
{
    ESP_LOGI(TAG, "Starting HTTP upload");

    esp_http_client_config_t config = {
        .url = SERVER_URL,
        .method = HTTP_METHOD_POST,
        .timeout_ms = 15000,
    };

    client = esp_http_client_init(&config);
    if (!client) return ESP_FAIL;

    esp_http_client_set_header(client, "Content-Type",
        "multipart/form-data; boundary=" BOUNDARY);

    /* ---------- Multipart Header ---------- */
    int header_len = snprintf(header_buf, sizeof(header_buf),
        "--" BOUNDARY "\r\n"
        "Content-Disposition: form-data; name=\"event_id\"\r\n\r\n"
        "%s\r\n"
        "--" BOUNDARY "\r\n"
        "Content-Disposition: form-data; name=\"file\"; filename=\"%s\"\r\n"
        "Content-Type: video/mp4\r\n\r\n",
        event_id, filename);

    int tail_len = snprintf(tail_buf, sizeof(tail_buf),
        "\r\n--" BOUNDARY "--\r\n");

    size_t total_len = header_len + content_length + tail_len;

    esp_err_t err = esp_http_client_open(client, total_len);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to open HTTP connection");
        return err;
    }

    esp_http_client_write(client, header_buf, header_len);

    ESP_LOGI(TAG, "HTTP upload started");
    return ESP_OK;
}

esp_err_t http_uploader_write(const uint8_t *data, size_t len)
{
    if (!client) return ESP_FAIL;
    esp_http_client_write(client, (const char *)data, len);
    return ESP_OK;
}

esp_err_t http_uploader_end(void)
{
    if (!client) return ESP_FAIL;

    esp_http_client_write(client, tail_buf, strlen(tail_buf));

    int status = esp_http_client_fetch_headers(client);
    ESP_LOGI(TAG, "HTTP Status = %d", status);

    esp_http_client_close(client);
    esp_http_client_cleanup(client);
    client = NULL;

    ESP_LOGI(TAG, "Upload finished");
    return ESP_OK;
}