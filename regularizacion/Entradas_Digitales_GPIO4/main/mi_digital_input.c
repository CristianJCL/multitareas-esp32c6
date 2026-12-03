#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

// Pines utilizados en el ejercicio de clase.
#define LED_PIN GPIO_NUM_2
#define BTN_PIN GPIO_NUM_4

void app_main(void)
{
    int button_state = 0;

    // Configura el LED como salida digital e inicia apagado.
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_PIN, 0);

    // Configura el pulsador como entrada digital.
    gpio_reset_pin(BTN_PIN);
    gpio_set_direction(BTN_PIN, GPIO_MODE_INPUT);

    // Activa la resistencia pull-down interna del ESP32-C6.
    // Sin pulsar, GPIO3 se mantiene en nivel bajo (0).
    gpio_set_pull_mode(BTN_PIN, GPIO_PULLDOWN_ONLY);

    while (1)
    {
        // Lee el pulsador y refleja su estado directamente en el LED.
        button_state = gpio_get_level(BTN_PIN);
        gpio_set_level(LED_PIN, button_state);

        // Pequeña pausa para evitar un ciclo ocupado innecesario.
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
