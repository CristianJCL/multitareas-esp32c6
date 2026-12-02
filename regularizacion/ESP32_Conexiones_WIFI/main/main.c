#include <stdio.h>

#include "esp_err.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"
#include "protocol_examples_common.h"

/*
 * Inicializa la memoria NVS utilizada por el subsistema Wi-Fi.
 * Si la partición no tiene páginas libres o contiene un formato más nuevo,
 * se borra y se vuelve a inicializar, tal como recomienda ESP-IDF.
 */
static void inicializar_nvs(void)
{
    esp_err_t resultado = nvs_flash_init();

    if (resultado == ESP_ERR_NVS_NO_FREE_PAGES ||
        resultado == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        resultado = nvs_flash_init();
    }

    ESP_ERROR_CHECK(resultado);
}

void app_main(void)
{
    /* 1. Inicializar almacenamiento no volátil. */
    inicializar_nvs();

    /* 2. Inicializar la pila de red y el bucle de eventos de ESP-IDF. */
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    /*
     * 3. Conectarse a la red configurada en idf.py menuconfig.
     * example_connect() pertenece a protocol_examples_common y espera
     * hasta establecer la conexión y obtener una dirección IP.
     */
    ESP_ERROR_CHECK(example_connect());

    /* 4. Recuperar la interfaz Wi-Fi en modo estación creada por ESP-IDF. */
    esp_netif_t *netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");

    if (netif == NULL) {
        printf("No hay interfaz Wi-Fi STA disponible.\n");
        return;
    }

    /* 5. Consultar y mostrar la información IPv4 obtenida mediante DHCP. */
    esp_netif_ip_info_t ip_info = {0};
    esp_err_t resultado = esp_netif_get_ip_info(netif, &ip_info);

    if (resultado != ESP_OK) {
        printf("No fue posible recuperar la informacion IP. Error: %d\n",
               (int)resultado);
        return;
    }

    printf("Conexion Wi-Fi establecida correctamente.\n");
    printf("IP: %d.%d.%d.%d\n", IP2STR(&ip_info.ip));
    printf("Mascara: %d.%d.%d.%d\n", IP2STR(&ip_info.netmask));
    printf("Gateway: %d.%d.%d.%d\n", IP2STR(&ip_info.gw));
}
