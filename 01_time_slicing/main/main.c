#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/gpio.h"

static const char *TAG = "SISTEMA";

/*
 * El material de la actividad usa GPIO 8 como referencia para el LED.
 * Si la placa tiene un LED RGB direccionable, gpio_set_level() puede no
 * encenderlo directamente. En ese caso, usar un LED externo con resistencia
 * en GPIO 8 o adaptar el pin/driver al modelo exacto de la placa.
 */
#define BLINK_GPIO GPIO_NUM_8

// TAREA 1: Parpadeo de un LED (simula control de periféricos)
static void vTareaLed(void *pvParameters)
{
    (void)pvParameters;

    gpio_reset_pin(BLINK_GPIO);
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

    uint8_t estado_led = 0;

    while (1) {
        estado_led = !estado_led;
        gpio_set_level(BLINK_GPIO, estado_led);
        ESP_LOGI("TAREA_LED", "Led cambiado a: %d", estado_led);

        // La tarea se bloquea 500 ms y cede el procesador.
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

// TAREA 2: Lectura de un sensor ficticio (simula adquisición de datos)
static void vTareaSensor(void *pvParameters)
{
    (void)pvParameters;

    int contador_lecturas = 0;

    while (1) {
        contador_lecturas++;
        ESP_LOGW("TAREA_SENSOR", "Leyendo sensor... Muestra #%d", contador_lecturas);

        // La tarea se bloquea 1000 ms y permite ejecutar otras tareas.
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "Iniciando configuracion de tareas en el unico nucleo del ESP32-C6...");

    BaseType_t tarea_led = xTaskCreate(
        vTareaLed,
        "ControlLed",
        2048,
        NULL,
        2,
        NULL
    );

    BaseType_t tarea_sensor = xTaskCreate(
        vTareaSensor,
        "LecturaSensor",
        2048,
        NULL,
        2,
        NULL
    );

    if (tarea_led != pdPASS || tarea_sensor != pdPASS) {
        ESP_LOGE(TAG, "No fue posible crear una o ambas tareas.");
        return;
    }

    ESP_LOGI(TAG, "Tareas creadas. app_main entra en monitoreo de bajo consumo.");

    while (1) {
        ESP_LOGI(TAG, "[Alerta] El sistema sigue vivo y estable.");
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
