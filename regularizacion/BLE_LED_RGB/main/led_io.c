/* Complemento del codelab de Internet de las Cosas, ITSUR, AD2026. */
#include "led_io.h"
#include <stdlib.h>
#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"

#define RGB_GPIO GPIO_NUM_8
#define BOOT_GPIO GPIO_NUM_9
static led_strip_handle_t tira;

void configurar_led(void)
{
    led_strip_config_t cfg = {
        .strip_gpio_num = RGB_GPIO,
        .max_leds = 1,
        .led_model = LED_MODEL_WS2812,
    };
    led_strip_rmt_config_t rmt = {.resolution_hz = 10000000};
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&cfg, &rmt, &tira));
    ESP_ERROR_CHECK(led_strip_clear(tira));
}

void controlar_led_rgb(uint8_t comando)
{
    uint8_t rojo = 0, verde = 0, azul = 0;
    if (comando == 1) azul = 50;
    else if (comando == 2) verde = 50;
    else if (comando == 3) rojo = 50;
    ESP_ERROR_CHECK(led_strip_set_pixel(tira, 0, rojo, verde, azul));
    ESP_ERROR_CHECK(led_strip_refresh(tira));
    ESP_LOGI("RGB", "Comando recibido: %u", comando);
}

static void tarea_boton(void *arg)
{
    (void)arg;
    int anterior = gpio_get_level(BOOT_GPIO);
    for (;;) {
        int actual = gpio_get_level(BOOT_GPIO);
        if (actual != anterior) {
            vTaskDelay(pdMS_TO_TICKS(50));
            actual = gpio_get_level(BOOT_GPIO);
            if (actual != anterior) {
                anterior = actual;
                /* BOOT es activo en bajo; el dato BLE es 1 al presionar. */
                gatt_svr_notificar_boton(actual == 0 ? 1 : 0);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void iniciar_boton_boot(void)
{
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << BOOT_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&cfg));
    if (xTaskCreate(tarea_boton, "boton_boot", 3072, NULL, 4, NULL) != pdPASS) {
        ESP_LOGE("BOOT", "No fue posible crear la tarea");
        abort();
    }
}
