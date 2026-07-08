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
                .pull_up_en = 1,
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


static void blink(void *pvParameters) {
    configure_led(BLINK_RED_GPIO);
    configure_led(BLINK_BLUE_GPIO);

    while (1) {
        ESP_LOGI(TAG, "Blinking %s", quick_blink ? "quickly" : "slowly");    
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


static void button_task(void *pvParameters) {
    configure_button(BLINK_BTN_GPIO);
    configure_button(BOOT_BTN_GPIO);

    while (1) {
        
    quick_blink_pressed = debounce(BLINK_BTN_GPIO) == BLINK_BTN_GPIO;
    slow_blink_pressed = !(debounce(BOOT_BTN_GPIO) == BOOT_BTN_GPIO);

        if(quick_blink_pressed) {
        ESP_LOGI(TAG, "Quick blink button pressed");
            quick_blink = true;
        } else if (slow_blink_pressed) {
            ESP_LOGI(TAG, "Slow blink button pressed");
            quick_blink = false;
        }
    
     vTaskDelay(pdMS_TO_TICKS(20)); 
    }

}



void app_main(void)
{
    xTaskCreate(blink, "blink", 4048, NULL, 5, NULL);
    xTaskCreate(button_task, "button_task", 4048, NULL, 5, NULL);
}