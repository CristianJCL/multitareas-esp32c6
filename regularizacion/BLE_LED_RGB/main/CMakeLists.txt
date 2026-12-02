set(srcs "main.c"
         "gatt_svr.c"
         "led_io.c")

idf_component_register(SRCS "${srcs}"
                       INCLUDE_DIRS "."
                       REQUIRES esp_driver_gpio)

