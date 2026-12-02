#pragma once
#include <stdbool.h>
#include <stdint.h>
void configurar_led(void);
void controlar_led_rgb(uint8_t comando);
void iniciar_boton_boot(void);
void gatt_svr_conexion(uint16_t conexion);
void gatt_svr_suscripcion(uint16_t atributo, bool habilitada);
void gatt_svr_notificar_boton(uint8_t presionado);
