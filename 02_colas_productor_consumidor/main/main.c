#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

static const char *TAG = "SISTEMA";

// Estructura de datos enviada entre tareas.
typedef struct {
    int id_lectura;
    float temperatura;
} datos_sensor_t;

static QueueHandle_t cola_sensor = NULL;

// TAREA 1: Productora. Simula una medicion y envia el dato a la cola.
static void vTareaProductora(void *pvParameters)
{
    (void)pvParameters;

    int contador = 0;
    datos_sensor_t muestra;

    while (1) {
        contador++;

        muestra.id_lectura = contador;
        muestra.temperatura = 22.5f + (contador % 5);

        ESP_LOGI("PRODUCTOR", "Enviando lectura #%d a la cola...", muestra.id_lectura);

        if (xQueueSend(cola_sensor, &muestra, 0) != pdPASS) {
            ESP_LOGE("PRODUCTOR", "Error: la cola esta llena.");
        }

        // Controla cada cuanto se produce una nueva lectura.
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

// TAREA 2: Consumidora. Permanece bloqueada hasta recibir un dato.
static void vTareaConsumidora(void *pvParameters)
{
    (void)pvParameters;

    datos_sensor_t dato_recibido;

    while (1) {
        if (xQueueReceive(cola_sensor, &dato_recibido, portMAX_DELAY) == pdPASS) {
            ESP_LOGW(
                "CONSUMIDOR",
                "Dato recibido. ID: %d, Temp: %.2f C",
                dato_recibido.id_lectura,
                dato_recibido.temperatura
            );
        }
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "Iniciando sistema de colas en un solo nucleo...");

    // Capacidad: 5 elementos del tipo datos_sensor_t.
    cola_sensor = xQueueCreate(5, sizeof(datos_sensor_t));

    if (cola_sensor == NULL) {
        ESP_LOGE(TAG, "Error al crear la cola.");
        return;
    }

    BaseType_t consumidor = xTaskCreate(
        vTareaConsumidora,
        "Consumidor",
        2048,
        NULL,
        2,
        NULL
    );

    BaseType_t productor = xTaskCreate(
        vTareaProductora,
        "Productor",
        2048,
        NULL,
        2,
        NULL
    );

    if (consumidor != pdPASS || productor != pdPASS) {
        ESP_LOGE(TAG, "No fue posible crear una o ambas tareas.");
        return;
    }

    ESP_LOGI(TAG, "Cola y tareas creadas correctamente.");
}
