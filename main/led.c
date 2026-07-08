#include "led.h"

#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


static const char *TAG = "led";


void led_task(void *pvParameters) {
    led_t *led = (led_t *)pvParameters;

    while (1) {
        ESP_LOGI(TAG, "LED on GPIO %d is %s", led->gpio_num, led->state ? "ON" : "OFF");
        gpio_set_level(led->gpio_num, led->state);
        vTaskDelay(pdMS_TO_TICKS(led->blink_period_ms));
    }
}

void led_init(led_t *led)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << led->gpio_num),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = 0,
        .pull_down_en = 0,
        .intr_type = GPIO_INTR_DISABLE,
    };

    gpio_config(&io_conf);
    gpio_set_level(led->gpio_num, 0);

    xTaskCreate(led_task, "led_task", 2024, led, 5, NULL);
}