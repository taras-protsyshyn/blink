#pragma once

#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

typedef struct {
    int gpio_num;
    volatile bool state;
    volatile uint32_t blink_period_ms;
} led_t;

void led_init(led_t *led);
