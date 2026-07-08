#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "sdkconfig.h"

#include "button.h"
#include "led.h"

static const char *TAG = "example";

#define BLINK_PERIOD_MS 400

uint32_t blink_period_ms =  BLINK_PERIOD_MS;

static button_t BLINK_BTN_GPIO = {
    .gpio_num = 14,
    .press_count = 0,
    .state = false
};

static button_t BOOT_BTN_GPIO = {
    .gpio_num = 0,
    .press_count = 0,
    .state = false
};

static led_t RED_LED = {
    .gpio_num = 20,
    .state = false,
    .blink_period_ms = BLINK_PERIOD_MS
};

static led_t BLUE_LED = {
    .gpio_num = 39,
    .state = false,
    .blink_period_ms = BLINK_PERIOD_MS
};

static void blink(void *pvParameters) {
    led_init(&RED_LED);
    led_init(&BLUE_LED);

    while (1) {
        RED_LED.blink_period_ms = blink_period_ms;
        BLUE_LED.blink_period_ms = blink_period_ms;
        
        RED_LED.state = !RED_LED.state;
        BLUE_LED.state = !BLUE_LED.state;

        vTaskDelay(pdMS_TO_TICKS(blink_period_ms));
    }
}

static void switch_led_blinking(void *pvParameters) {
    button_init(&BLINK_BTN_GPIO);
    button_init(&BOOT_BTN_GPIO);

    while (1) {
        if(BLINK_BTN_GPIO.state) {
            blink_period_ms = BLINK_PERIOD_MS / 4;
            // boot потрібно реверсувати бо кнопка по замовчуванню в HIGHT стані, а при натисканні LOW 
        } else if (!(BOOT_BTN_GPIO.state)) {
            blink_period_ms = BLINK_PERIOD_MS ;
        }
    
     vTaskDelay(pdMS_TO_TICKS(20)); 
    }
}

void app_main(void)
{
    xTaskCreate(blink, "blink", 4048, NULL, 5, NULL);
    xTaskCreate(switch_led_blinking, "switch_led_blinking", 4048, NULL, 5, NULL);
}