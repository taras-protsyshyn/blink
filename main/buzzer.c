#include "buzzer.h"

#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "esp_err.h"


#define BUZZER_GPIO             (16)                 // Сигнальний пін S вашого HW-508
#define LEDC_TIMER              LEDC_TIMER_0
#define LEDC_MODE               LEDC_LOW_SPEED_MODE // Для ESP32-S3 використовується Low Speed Mode
#define LEDC_CHANNEL            LEDC_CHANNEL_0
#define LEDC_DUTY_RES           LEDC_TIMER_10_BIT   // 10-бітна роздільна здатність (0-1023)
#define LEDC_INITIAL_DUTY       (512)  

static const char *TAG = "buzzer";

// Функція для запуску звуку певної частоти
void buzzer_set_tone(uint32_t freq_hz) {
    if (freq_hz == 0) {
        // Якщо частота 0 — вимикаємо звук (встановлюємо Duty в 0)
        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 0);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
    } else {
        // Змінюємо частоту таймера
        ledc_set_freq(LEDC_MODE, LEDC_TIMER, freq_hz);
        // Повертаємо гучність (50% duty cycle)
        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, LEDC_INITIAL_DUTY);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
    }
}

void play_note(uint32_t freq_hz, uint32_t duration_ms) {
    buzzer_set_tone(freq_hz);
    vTaskDelay(pdMS_TO_TICKS(duration_ms));
    buzzer_set_tone(0);
}

void init_buzzer() {
    // 1. Конфігурація таймера LEDC
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .timer_num        = LEDC_TIMER,
        .duty_resolution  = LEDC_DUTY_RES,
        .freq_hz          = 2000,  // Стартова частота за замовчуванням (2 кГц)
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = BUZZER_GPIO,
        .duty           = 0, 
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

    ESP_LOGI(TAG, "Бузер HW-508 успішно ініціалізовано через LEDC!");
}




