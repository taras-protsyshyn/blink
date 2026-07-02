#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "sdkconfig.h"

static const char *TAG = "example";

#define BLINK_RED_GPIO 20 
#define BLINK_BLUE_GPIO 39
#define BLINK_PERIOD_MS 250

static uint8_t s_led_state = 0;

static void configure_led(uint8_t gpio_num)
{
    gpio_reset_pin(gpio_num);
    gpio_set_direction(gpio_num, GPIO_MODE_OUTPUT);
}

static void blink_led(uint8_t gpio_num, uint16_t offset_ms)
{
    vTaskDelay(offset_ms / portTICK_PERIOD_MS);
    ESP_LOGI(TAG, "Turning the LED on GPIO %d %s!", gpio_num, s_led_state ? "ON" : "OFF");
    gpio_set_level(gpio_num, s_led_state);
}

void app_main(void)
{
    configure_led(BLINK_RED_GPIO);
    configure_led(BLINK_BLUE_GPIO);

    while (1) {
        blink_led(BLINK_RED_GPIO, 0);
        blink_led(BLINK_BLUE_GPIO, BLINK_PERIOD_MS / 2);
        s_led_state = !s_led_state;
        vTaskDelay(BLINK_PERIOD_MS / portTICK_PERIOD_MS);
    }
}