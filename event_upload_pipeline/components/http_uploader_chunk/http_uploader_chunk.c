#include "http_uploader_chunk.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include <string.h>
#include <stdio.h>

#define TAG "HTTP_CHUNK"

#define SERVER_URL "https://11f9-200-17-36-145.ngrok-free.app/upload-chunk"
#define CHUNK_SIZE 4096

#define DEVICE_ID  "1"
#define ADDRESS_ID "1"
#define FILE_ID    "1"

static esp_err_t send_chunk(const uint8_t *data,
                            int len,
                            int chunk_index,
                            int total_chunks,
                            const char *filename,
                            const char *event_id)
{
    esp_http_client_config_t config = {
        .url = SERVER_URL,
        .method = HTTP_METHOD_POST,
        .timeout_ms = 10000,
    };

    esp_http_client_handle_t client = esp_http_client_init(&config);

    char chunk_str[16], total_str[16];
    snprintf(chunk_str, sizeof(chunk_str), "%d", chunk_index);
    snprintf(total_str, sizeof(total_str), "%d", total_chunks);

    esp_http_client_set_header(client, "x-chunk-number", chunk_str);
    esp_http_client_set_header(client, "x-total-chunks", total_str);
    esp_http_client_set_header(client, "x-file-id", FILE_ID);

    // boundary
    const char *boundary = "----ESP32Boundary";

    char header[512];
    int header_len = snprintf(header, sizeof(header),
        "--%s\r\n"
        "Content-Disposition: form-data; name=\"deviceId\"\r\n\r\n%s\r\n"

        "--%s\r\n"
        "Content-Disposition: form-data; name=\"addressId\"\r\n\r\n%s\r\n"

        "--%s\r\n"
        "Content-Disposition: form-data; name=\"dateTime\"\r\n\r\n%s\r\n"

        "--%s\r\n"
        "Content-Disposition: form-data; name=\"filename\"\r\n\r\n%s\r\n"

        "--%s\r\n"
        "Content-Disposition: form-data; name=\"chunk\"; filename=\"%s.part%d\"\r\n"
        "Content-Type: application/octet-stream\r\n\r\n",
        boundary, DEVICE_ID,
        boundary, ADDRESS_ID,
        boundary, event_id,
        boundary, filename,
        boundary, filename, chunk_index
    );

    char footer[64];
    int footer_len = snprintf(footer, sizeof(footer),
        "\r\n--%s--\r\n", boundary);

    int total_len = header_len + len + footer_len;

    esp_http_client_set_header(client, "Content-Type",
        "multipart/form-data; boundary=----ESP32Boundary");

    esp_http_client_open(client, total_len);

    esp_http_client_write(client, header, header_len);
    esp_http_client_write(client, (const char *)data, len);
    esp_http_client_write(client, footer, footer_len);

    int status = esp_http_client_fetch_headers(client);

    if (status <= 0) {
        ESP_LOGE(TAG, "HTTP error");
        esp_http_client_cleanup(client);
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Chunk %d/%d enviado", chunk_index, total_chunks);

    esp_http_client_cleanup(client);
    return ESP_OK;
}

esp_err_t http_uploader_send_file(const char *filepath,
                                  const char *event_id)
{
    FILE *f = fopen(filepath, "rb");
    if (!f) {
        ESP_LOGE(TAG, "Falha ao abrir arquivo");
        return ESP_FAIL;
    }

    fseek(f, 0, SEEK_END);
    int file_size = ftell(f);
    rewind(f);

    int total_chunks = (file_size + CHUNK_SIZE - 1) / CHUNK_SIZE;

    ESP_LOGI(TAG, "Arquivo: %s (%d bytes)", filepath, file_size);
    ESP_LOGI(TAG, "Total chunks: %d", total_chunks);

    uint8_t buffer[CHUNK_SIZE];

    char filename[64];
    snprintf(filename, sizeof(filename), "%s.mp4", event_id);

    for (int i = 0; i < total_chunks; i++) {
        int read_bytes = fread(buffer, 1, CHUNK_SIZE, f);

        if (read_bytes <= 0) {
            ESP_LOGE(TAG, "Erro leitura");
            fclose(f);
            return ESP_FAIL;
        }

        if (send_chunk(buffer, read_bytes, i + 1, total_chunks,
                       filename, event_id) != ESP_OK) {
            ESP_LOGE(TAG, "Erro no chunk %d", i);
            fclose(f);
            return ESP_FAIL;
        }
    }

    fclose(f);

    ESP_LOGI(TAG, "Upload completo!");
    return ESP_OK;
}