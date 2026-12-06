#include <string.h>


#include "esp_system.h"
#include "esp_event.h"
#include "freertos/FreeRTOS.h"
#include "esp_log.h"
#include "esp_phy_init.h" // for get_phy_version_str
#include "esp_netif.h"
#include "esp_mac.h"

#include "hardware.h"
#include "mac.h"

static const char* TAG = "main";

#if !(CONFIG_IDF_TARGET_ESP32 || CONFIG_IDF_TARGET_ESP32S3 || CONFIG_IDF_TARGET_ESP32C3)
#error "No Wi-Fi MAC register table for this target, see main/mac_regs.h"
#endif

#if (!(ESP_IDF_VERSION_MAJOR == 5 && ESP_IDF_VERSION_MINOR == 0 && ESP_IDF_VERSION_PATCH == 1))
#error "This project currently still uses the proprietary wifi library for initialization, this was only tested with ESP-IDF v5.0.1"
#endif

void app_main(void) {
#if CONFIG_IDF_TARGET_ESP32
	const char* actual_version_string = get_phy_version_str();
	const char* expected_version_string = "4670,719f9f6,Feb 18 2021,17:07:07";
	if (strcmp(expected_version_string, actual_version_string) != 0) {
		ESP_LOGE(TAG, "get_phy_version_str() wrong: is '%s' but should be '%s'", actual_version_string, expected_version_string);
		abort();
	}
#endif

	ESP_ERROR_CHECK(esp_read_mac(iface_1_mac_addr, ESP_MAC_WIFI_STA));
	ESP_ERROR_CHECK(esp_read_mac(iface_2_mac_addr, ESP_MAC_WIFI_SOFTAP));
	ESP_LOGI(TAG, "STA MAC " MACSTR " AP MAC " MACSTR, MAC2STR(iface_1_mac_addr), MAC2STR(iface_2_mac_addr));

	esp_netif_init();
	// Low priority numbers denote low priority tasks.
	xTaskCreatePinnedToCore(&wifi_hardware_task, "wifi_hardware", 4096, NULL, /*prio*/ 23, NULL, /*core*/ 0);
	openmac_netif_start();
}
