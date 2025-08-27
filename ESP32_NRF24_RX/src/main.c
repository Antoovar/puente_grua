
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "nrf24.h"

#define PIN_NUM_MISO 19
#define PIN_NUM_MOSI 23
#define PIN_NUM_CLK  18
#define PIN_NUM_CS   5

void app_main(void) {
    spi_bus_config_t buscfg = {
        .miso_io_num = PIN_NUM_MISO,
        .mosi_io_num = PIN_NUM_MOSI,
        .sclk_io_num = PIN_NUM_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };

    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 1 * 1000 * 1000,
        .mode = 0,
        .spics_io_num = PIN_NUM_CS,
        .queue_size = 1,
    };

    spi_bus_initialize(HSPI_HOST, &buscfg, SPI_DMA_CH_AUTO);
    spi_device_handle_t spi;
    spi_bus_add_device(HSPI_HOST, &devcfg, &spi);

    nrf24_init(spi);
    nrf24_set_rx_mode();

    uint8_t buffer[32];

    while (1) {
        if (nrf24_receive(buffer, sizeof(buffer))) {
            ESP_LOGI("NRF24_RX", "Mensaje recibido: %s", buffer);
        } else {
            ESP_LOGI("NRF24_RX", "No hay datos");
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
