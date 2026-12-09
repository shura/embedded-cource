#include <stdio.h>

#include "driver/rmt_tx.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_GPIO 48
#define RMT_RESOLUTION_HZ 10000000 // 0.1 us per tick

static rmt_channel_handle_t led_channel;
static rmt_encoder_handle_t bytes_encoder;
static rmt_encoder_handle_t copy_encoder;

// WS2812 reset: line held low for >50 us
static const rmt_symbol_word_t reset_symbol = {
    .level0 = 0, .duration0 = 250, .level1 = 0, .duration1 = 250,
};

static void led_init(void) {
    rmt_tx_channel_config_t channel_config = {
        .gpio_num = LED_GPIO,
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = RMT_RESOLUTION_HZ,
        .mem_block_symbols = 64,
        .trans_queue_depth = 4,
    };
    ESP_ERROR_CHECK(rmt_new_tx_channel(&channel_config, &led_channel));

    rmt_bytes_encoder_config_t bytes_config = {
        .bit0 = {.level0 = 1, .duration0 = 3, .level1 = 0, .duration1 = 9},
        .bit1 = {.level0 = 1, .duration0 = 9, .level1 = 0, .duration1 = 3},
        .flags.msb_first = 1,
    };
    ESP_ERROR_CHECK(rmt_new_bytes_encoder(&bytes_config, &bytes_encoder));

    rmt_copy_encoder_config_t copy_config = {};
    ESP_ERROR_CHECK(rmt_new_copy_encoder(&copy_config, &copy_encoder));

    ESP_ERROR_CHECK(rmt_enable(led_channel));
}

static void led_set(uint8_t r, uint8_t g, uint8_t b) {
    const uint8_t grb[3] = {g, r, b};
    rmt_transmit_config_t tx_config = {.loop_count = 0};

    ESP_ERROR_CHECK(rmt_transmit(led_channel, bytes_encoder, grb, sizeof(grb), &tx_config));
    ESP_ERROR_CHECK(rmt_transmit(led_channel, copy_encoder, &reset_symbol, sizeof(reset_symbol), &tx_config));
    ESP_ERROR_CHECK(rmt_tx_wait_all_done(led_channel, portMAX_DELAY));
}

static void blink(uint32_t on_ms, uint32_t off_ms) {
    led_set(0, 0, 16);
    vTaskDelay(pdMS_TO_TICKS(on_ms));
    led_set(0, 0, 0);
    vTaskDelay(pdMS_TO_TICKS(off_ms));
}

void app_main(void) {
    led_init();

    while (1) {
        printf("Hello, ESP32-S3!\n");

        blink(300, 300);
        blink(300, 300);
        blink(300, 600);
    }
}
