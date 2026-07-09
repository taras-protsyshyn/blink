/* Photo ADC — читання значення з фоторезистора у консоль */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

static const char *TAG = "photo_adc";

#define PHOTO_ADC_UNIT     ADC_UNIT_1
#define PHOTO_ADC_CHANNEL  ADC_CHANNEL_4      // GPIO 5 на ESP32-S3
#define PHOTO_ADC_ATTEN    ADC_ATTEN_DB_12    // повний діапазон ~0..3.1 В


// Налаштування LEDC / PWM (Світлодіод)
#define LEDC_PIN           GPIO_NUM_47
#define LEDC_MODE          LEDC_LOW_SPEED_MODE
#define LEDC_CHANNEL       LEDC_CHANNEL_0
#define LEDC_TIMER         LEDC_TIMER_0
#define LEDC_DUTY_RES      LEDC_TIMER_8_BIT // Роздільна здатність 8 біт (0-255)
#define LEDC_FREQUENCY     5000             // Частота ШІМ 5 кГц


static adc_oneshot_unit_handle_t s_adc;

static void configure_led(void)
{
    // Налаштування GPIO для LEDC (PWM)
    gpio_reset_pin(LEDC_PIN);
    gpio_set_direction(LEDC_PIN, GPIO_MODE_OUTPUT);

    // Налаштування LEDC (PWM)
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .timer_num        = LEDC_TIMER,
        .duty_resolution  = LEDC_DUTY_RES,
        .freq_hz          = LEDC_FREQUENCY,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = LEDC_PIN,
        .duty             = 0, // Вмикаємо живлення фоторезистора   = 0, // Початковий Duty 0 (вимкнено)
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
}


static void configure_adc(void)
{
    adc_oneshot_unit_init_cfg_t init_cfg = {
        .unit_id = PHOTO_ADC_UNIT,
    };
    adc_oneshot_new_unit(&init_cfg, &s_adc);

    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten    = PHOTO_ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    adc_oneshot_config_channel(s_adc, PHOTO_ADC_CHANNEL, &chan_cfg);
}

void app_main(void)
{
    configure_adc();
    configure_led();
    ESP_LOGI(TAG, "Photoresistor on ADC1_CH%d (GPIO5)", PHOTO_ADC_CHANNEL);

    int raw = 0;
    uint32_t led_duty;

    while (1) {
        adc_oneshot_read(s_adc, PHOTO_ADC_CHANNEL, &raw);
        ESP_LOGI(TAG, "raw = %d", raw);
 
        led_duty = ((4095 - raw) * 255) / 4095;

        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, led_duty);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
        
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}