# Control de LED RGB y botón BOOT por BLE

Internet de las Cosas, SE3A, ITSUR. Cristian José Cañedo López.

Complemento reconstruido el 2 de diciembre de 2026 para reunir el código completo de la práctica documentada por el equipo. La base es el ejemplo oficial `bleprph` de ESP-IDF **v6.1**, conservando sus licencias y UUID. Las modificaciones se concentran en `main/led_io.c`, los eventos GAP de `main/main.c` y la escritura/notificación de `main/gatt_svr.c`.

## Preparación

Se necesita ESP-IDF v6.1 y una ESP32-C6 con LED RGB WS2812 en GPIO8 y botón BOOT en GPIO9. Las utilidades comunes de NimBLE se resuelven desde la instalación de ESP-IDF mediante el manifiesto oficial. No se incluyen `build/` ni credenciales.

```text
idf.py set-target esp32c6
idf.py build
idf.py -p COMx flash monitor
```

Sustituir COMx por el puerto de la placa. El gestor de componentes obtiene `espressif/led_strip` 3.x. No mezclar un proyecto ya configurado con otra versión mayor de ESP-IDF sin limpiar y revisar su configuración.

## Comprobación con nRF Connect

1. Conectarse a `nimble-bleprph` o `nimble-bleprph-e`.
2. Abrir el servicio `59462f12-9543-9999-12c8-58b459a2712d` y la característica de lectura, escritura y notificaciones del ejemplo.
3. Escribir **un byte en HEX**: `01` azul, `02` verde, `03` rojo, `00` apagado. No enviar los caracteres de texto "01".
4. Activar Notify en esa característica.
5. Presionar BOOT: llega `01`. Soltarlo: llega `00`. Hay un filtro de rebote de 50 ms.
6. Desconectar y volver a conectar para comprobar que el anuncio BLE se reanuda.

Las notificaciones del botón no sustituyen el último comando RGB leído en la característica. La tarea del botón solo transmite cuando existe una conexión suscrita.

## Estado de validación

Se revisó la integración respecto al ejemplo oficial y al codelab del profesor. **Esta reconstrucción no se compiló ni se ejecutó sobre una ESP32-C6 en esta sesión**. Las fotografías del informe original pertenecen a la práctica previa del equipo; no se presentan como una ejecución de esta reconstrucción. Para cerrar la evidencia, compilar en el entorno de clase y repetir los pasos anteriores con la placa.

## Fuentes

- Ejemplo oficial: https://github.com/espressif/esp-idf/tree/v6.1/examples/bluetooth/nimble/bleprph
- Material de clase: https://docs.google.com/document/d/1qriSpUCrn8IrqNxubhgHe7mbgB4j3HRv-vgkKlLlBSE/edit
- Instrucciones: https://classroom.google.com/c/ODcyMjg0MjMyOTQx/a/ODk5Mzc2MjkzMzky/details
