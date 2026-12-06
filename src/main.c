#include <stdio.h>

#include "driver/gpio.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_GPIO GPIO_NUM_8

void app_main(void) {
    ESP_ERROR_CHECK(gpio_reset_pin(LED_GPIO));
    ESP_ERROR_CHECK(gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT));

    while (1) {
        printf("Hello, ESP32!\n");

        // The onboard LED is active-low.
        ESP_ERROR_CHECK(gpio_set_level(LED_GPIO, 0));
        vTaskDelay(pdMS_TO_TICKS(500));
        ESP_ERROR_CHECK(gpio_set_level(LED_GPIO, 1));
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}