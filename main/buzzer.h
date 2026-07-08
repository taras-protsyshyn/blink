#pragma once

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>


void init_buzzer(void);
void play_note(uint32_t freq_hz, uint32_t duration_ms);

