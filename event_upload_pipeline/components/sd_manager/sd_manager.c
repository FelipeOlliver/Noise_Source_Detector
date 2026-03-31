#include "sd_manager.h"

#include <stdio.h>
#include <string.h>
#include <sys/unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <stdlib.h>

#include "esp_log.h"
#include "driver/spi_common.h"
#include "driver/sdspi_host.h"
#include "sdmmc_cmd.h"
#include "esp_vfs_fat.h"
#include "sd_manager.h"

static const char *TAG = "SD_MANAGER";

#define MOUNT_POINT "/sdcard"

/* Pinout LOLIN S3 PRO */
#define PIN_NUM_MISO 13
#define PIN_NUM_MOSI 11
#define PIN_NUM_CLK  12
#define PIN_NUM_CS   46

static sdmmc_card_t *card;

esp_err_t sd_manager_init(void)
{
    esp_err_t ret;

    ESP_LOGI(TAG, "Initializing SD card");

    sdmmc_host_t host = SDSPI_HOST_DEFAULT();
    host.slot = SPI2_HOST;

    spi_bus_config_t bus_cfg = {
        .mosi_io_num = PIN_NUM_MOSI,
        .miso_io_num = PIN_NUM_MISO,
        .sclk_io_num = PIN_NUM_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4000,
    };

    ret = spi_bus_initialize(host.slot, &bus_cfg, SDSPI_DEFAULT_DMA);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize SPI bus.");
        return ret;
    }

    sdspi_device_config_t slot_config = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot_config.gpio_cs = PIN_NUM_CS;
    slot_config.host_id = host.slot;

    esp_vfs_fat_sdmmc_mount_config_t mount_config = {
        .format_if_mount_failed = false,
        .max_files = 5,
        .allocation_unit_size = 16 * 1024
    };

    ret = esp_vfs_fat_sdspi_mount(
        MOUNT_POINT,
        &host,
        &slot_config,
        &mount_config,
        &card
    );

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to mount filesystem.");
        return ret;
    }

    ESP_LOGI(TAG, "SD card mounted successfully.");

    sdmmc_card_print_info(stdout, card);

    return ESP_OK;
}

void sd_manager_list_files(const char *path)
{
    ESP_LOGI(TAG, "Listing files in: %s", path);

    DIR *dir = opendir(path);
    if (!dir) {
        ESP_LOGE(TAG, "Failed to open directory");
        return;
    }

    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        ESP_LOGI(TAG, "File: %s", entry->d_name);
    }

    closedir(dir);
}

esp_err_t sd_stream_file(const char *path,
                         size_t chunk_size,
                         sd_chunk_callback_t callback)
{
    if (!path || !callback || chunk_size == 0) {
        ESP_LOGE(TAG, "Invalid parameters");
        return ESP_ERR_INVALID_ARG;
    }

    ESP_LOGI(TAG, "Streaming file: %s", path);

    FILE *f = fopen(path, "rb");
    if (!f) {
        ESP_LOGE(TAG, "Failed to open file");
        return ESP_FAIL;
    }

    uint8_t *buffer = malloc(chunk_size);
    if (!buffer) {
        ESP_LOGE(TAG, "Buffer allocation failed");
        fclose(f);
        return ESP_ERR_NO_MEM;
    }

    size_t total = 0;
    size_t read_bytes;

    while ((read_bytes = fread(buffer, 1, chunk_size, f)) > 0) {
        total += read_bytes;

        ESP_LOGI(TAG, "Chunk read: %u bytes (total: %u)",
                 (unsigned)read_bytes, (unsigned)total);

        callback(buffer, read_bytes);
    }

    ESP_LOGI(TAG, "Streaming finished. Total bytes: %u", (unsigned)total);

    free(buffer);
    fclose(f);
    return ESP_OK;
}

size_t sd_get_file_size(const char *path)
{
    struct stat st;
    if (stat(path, &st) == 0) {
        return st.st_size;
    }
    return 0;
}