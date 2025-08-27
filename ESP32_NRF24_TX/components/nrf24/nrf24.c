#include "nrf24.h"
#include "esp_log.h"
#include "driver/gpio.h"

static spi_device_handle_t nrf24_spi;
static const char *TAG = "NRF24";

#define PIN_NUM_CE 4  // GPIO4 para CE

void nrf24_init(spi_device_handle_t spi) {
    nrf24_spi = spi;

    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << PIN_NUM_CE),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);

    gpio_set_level(PIN_NUM_CE, 0); // CE LOW inicialmente (standby)
    ESP_LOGI(TAG, "nRF24 inicializado");
}

void nrf24_set_tx_mode(void) {
    gpio_set_level(PIN_NUM_CE, 1); // CE HIGH para TX/RX
    ESP_LOGI(TAG, "Modo TX configurado");
}

void nrf24_set_rx_mode(void) {
    gpio_set_level(PIN_NUM_CE, 1); // CE HIGH para RX
    ESP_LOGI(TAG, "Modo RX configurado");
}

bool nrf24_send(uint8_t *data, size_t len) {
    ESP_LOGI(TAG, "Simulando envio de datos: %s", data);
    return true;
}

bool nrf24_receive(uint8_t *data, size_t len) {
    static int counter = 0;
    if (counter++ % 5 == 0) {
        snprintf((char *)data, len, "Simulado mensaje %d", counter);
        return true;
    }
    return false;
}
