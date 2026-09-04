# Ejercicios de multitareas en un solo núcleo - ESP32-C6

Actividad de **Internet de las Cosas** sobre multitarea con FreeRTOS en un ESP32-C6 de un solo núcleo.

## Contenido

- `01_time_slicing/`: dos tareas con la misma prioridad que ceden CPU mediante `vTaskDelay()`.
- `02_colas_productor_consumidor/`: comunicación entre tareas usando una cola de FreeRTOS.
- `evidencias/`: guía exacta de las fotografías/capturas que deben tomarse durante la prueba física.

## Requisitos

- ESP32-C6
- ESP-IDF
- Cable USB de datos
- Puerto serie real detectado por el sistema
- Para el ejemplo 1: LED compatible con el GPIO usado. El material usa GPIO 8 como referencia.

## Compilar y ejecutar el ejemplo 1

```bash
cd 01_time_slicing
idf.py set-target esp32c6
idf.py build
idf.py -p <PUERTO_REAL> flash monitor
```

Para salir del monitor: `Ctrl+]`.

## Compilar y ejecutar el ejemplo 2

```bash
cd 02_colas_productor_consumidor
idf.py set-target esp32c6
idf.py build
idf.py -p <PUERTO_REAL> flash monitor
```

## Resultado esperado del ejemplo 1

El monitor debe mostrar mensajes de las dos tareas intercalados. La tarea del LED trabaja cada 500 ms y la tarea que simula el sensor cada 1000 ms. `app_main` reporta periódicamente que el sistema continúa activo.

## Resultado esperado del ejemplo 2

Cada 2 segundos la tarea productora genera una estructura con ID y temperatura simulada, la envía a la cola y la tarea consumidora despierta para procesarla. Cuando no existen datos, la consumidora permanece bloqueada en `xQueueReceive(..., portMAX_DELAY)`.

## Nota sobre el LED

El documento de la actividad usa `GPIO_NUM_8` como referencia. Algunas placas ESP32-C6 incorporan un LED RGB direccionable y no un LED simple conectado directamente al GPIO, por lo que `gpio_set_level()` puede no producir un parpadeo visible. Si ocurre, conserva la evidencia del monitor serie y usa un LED externo con resistencia o adapta el código al modelo exacto de tu placa.

## Autor

Completar con los datos del alumno antes de entregar.
