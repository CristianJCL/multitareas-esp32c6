cmake_minimum_required(VERSION 3.5)

# Componente común de los ejemplos de ESP-IDF. Proporciona example_connect()
# y la configuración de SSID/contraseña desde idf.py menuconfig.
set(EXTRA_COMPONENT_DIRS $ENV{IDF_PATH}/examples/common_components/protocol_examples_common)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32_conexiones_wifi)
