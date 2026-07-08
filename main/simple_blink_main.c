#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "sdkconfig.h"

static const char *TAG = "example";

#define BOOT_BTN_GPIO 0
#define BLINK_RED_GPIO 20 
#define BLINK_BLUE_GPIO 39
#define BLINK_BTN_GPIO 14
#define BLINK_PERIOD_MS 200

static uint8_t s_red_led_state = 0;
static uint8_t s_blue_led_state = 0;

bool quick_blink = false;

bool quick_blink_pressed = false;
bool slow_blink_pressed = false;

static void configure_led(uint8_t gpio_num)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << gpio_num),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = 0,
        .pull_down_en = 0,
        .intr_type = GPIO_INTR_DISABLE,
    };

    gpio_config(&io_conf);
    gpio_set_level(gpio_num, 0);
  }

static void configure_button(uint8_t gpio_num)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << gpio_num),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = 0,
        .pull_down_en = 0,
        .intr_type = GPIO_INTR_DISABLE,
    };

    gpio_config(&io_conf);
}

static int debounce(int8_t gpio_num)
{
  if(gpio_get_level(gpio_num) != 1) {
    return -1;
  } 

  vTaskDelay(pdMS_TO_TICKS(20));

  if(gpio_get_level(gpio_num) == 0) {
    return -1;
  }

  return gpio_num;
}



void app_main(void)
{
    configure_led(BLINK_RED_GPIO);
    configure_led(BLINK_BLUE_GPIO);

    configure_button(BLINK_BTN_GPIO);
    configure_button(BOOT_BTN_GPIO);

    while (1) {
        quick_blink_pressed = (BLINK_BTN_GPIO == debounce(BLINK_BTN_GPIO));
        slow_blink_pressed = !(BOOT_BTN_GPIO == debounce(BOOT_BTN_GPIO));
        
        if(quick_blink_pressed) {
            quick_blink = true;
        } else if (slow_blink_pressed) {
            quick_blink = false;
        }
        
        if(quick_blink) {
            gpio_set_level(BLINK_RED_GPIO, s_red_led_state);
            s_red_led_state = !s_red_led_state; 
            vTaskDelay(pdMS_TO_TICKS(BLINK_PERIOD_MS / 3));

            gpio_set_level(BLINK_BLUE_GPIO, s_blue_led_state);
            s_blue_led_state = !s_blue_led_state;
            vTaskDelay(pdMS_TO_TICKS(BLINK_PERIOD_MS / 3));
        } else {
            gpio_set_level(BLINK_RED_GPIO, s_red_led_state);
            s_red_led_state = !s_red_led_state; 
            vTaskDelay(pdMS_TO_TICKS(BLINK_PERIOD_MS));

            gpio_set_level(BLINK_BLUE_GPIO, s_blue_led_state);
            s_blue_led_state = !s_blue_led_state;
            vTaskDelay(pdMS_TO_TICKS(BLINK_PERIOD_MS));
        }
    }
}