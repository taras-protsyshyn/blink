#pragma once

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int gpio_num;
    volatile uint32_t press_count;
    volatile bool state;
} button_t;

void button_init(button_t *button);

