#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/adc.h"
#include "driver/gpio.h"

#define VRX_PIN ADC1_CHANNEL_6  // GPIO34
#define VRY_PIN ADC1_CHANNEL_7  // GPIO35
#define SW_PIN  32              // GPIO32 para el botón

void app_main(void) {
    // Configuración ADC
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(VRX_PIN, ADC_ATTEN_DB_11);
    adc1_config_channel_atten(VRY_PIN, ADC_ATTEN_DB_11);

    // Configuración GPIO botón SW
    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << SW_PIN,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    while (1) {
        int vrx = adc1_get_raw(VRX_PIN);
        int vry = adc1_get_raw(VRY_PIN);
        int sw = gpio_get_level(SW_PIN);

        printf("Joystick VRX: %d | VRY: %d | SW: %d\n", vrx, vry, sw);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
