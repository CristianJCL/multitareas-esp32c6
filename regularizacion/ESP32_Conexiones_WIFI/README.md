# ESP32: Conexiones WIFI

Internet de las Cosas, SE3A, ITSUR. Cristian José Cañedo López.

Código recuperado del ZIP entregado en Classroom, conservado como proyecto abierto. Inicializa NVS, `esp_netif`, el bucle de eventos y `example_connect()`. Después imprime dirección IP, máscara y gateway. Las credenciales se capturan localmente con `menuconfig`.

```text
idf.py set-target esp32c6
idf.py menuconfig
idf.py build
idf.py -p COMx flash monitor
```

En Example Connection Configuration se configuran el SSID y la contraseña. Sustituir COMx por el puerto real. El componente `protocol_examples_common` se obtiene desde la instalación de ESP-IDF; su ruta se declara en el CMakeLists de la raíz.

Para la revisión: mostrar IP, máscara y gateway reales en el monitor y explicar DHCP, NVS y la diferencia entre asociarse al Wi-Fi y obtener IP. No se adjunta una captura inventada del monitor.

Consigna: https://classroom.google.com/c/ODcyMjg0MjMyOTQx/a/ODI2NDM1MjUwMDQz/details
