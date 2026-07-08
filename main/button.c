#include "button.h"

#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "button";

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

void button_task(void *pvParameters) {
    button_t *button = (button_t *)pvParameters;

    while (1) {
        int pressed_gpio = debounce(button->gpio_num);

        if (pressed_gpio == button->gpio_num) {
            button->press_count++;
            button->state = true;
            ESP_LOGI(TAG, "Button pressed on GPIO %d", button->gpio_num);
        } else {
            button->state = false;
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}


void button_init(button_t *button) {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << button->gpio_num),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = 1,
        .pull_down_en = 0,
        .intr_type = GPIO_INTR_DISABLE,
    };

    gpio_config(&io_conf);
    xTaskCreate(button_task, "button_task", 2024, button, 5, NULL);
}



