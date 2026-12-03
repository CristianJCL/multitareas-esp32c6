# Entradas digitales: variante del informe de equipo

Cristian José Cañedo López. Internet de las Cosas, SE3A, ITSUR.

Esta variante conserva el proyecto individual y ajusta solamente el pulsador a GPIO4 para que coincida con el informe de equipo entregado en Classroom. LED en GPIO2 con resistencia limitadora de 220-330 ohm. Pulsador entre GPIO4 y 3.3 V. Se utiliza pull-down interno; no conectar 5 V al GPIO.

Compilar y cargar desde ESP-IDF: `idf.py set-target esp32c6`, `idf.py build`, `idf.py -p COMx flash monitor`.

La tabla de verdad es: botón libre, entrada 0 y LED apagado; botón presionado, entrada 1 y LED encendido. La versión individual anterior en el repositorio original usa GPIO3; cada código debe conectarse según sus propias constantes.

Este ajuste no fue flasheado en una placa durante esta sesión. Las evidencias físicas conservadas corresponden al trabajo previo del equipo.
