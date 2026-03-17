#include "wifi_manager.h"
#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_log.h"
#include "esp_netif.h"

static const char *TAG = "WIFI_MGR";

esp_err_t wifi_manager_init(void) {
    // Initialize NVS flash for Wi-Fi credentials
    esp_err_t ret = nvs_flash_init();

    // Handle NVS initialization errors (e.g., no free pages or new version found)
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // Network Interface & Event Loop Initialization
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta(); // Creates the station interface

    // Wi-Fi Configuration with default settings
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    // Set Mode to Station (STA) 
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
      
    ESP_LOGI(TAG, "NVS Flash initialized successfully. Fetching credentials....");
    ESP_LOGI(TAG, "SSID: %s", CONFIG_ESP_WIFI_SSID);

    // Stubbing the connect call for simulation use case
    ESP_LOGI(TAG, "Wi-Fi Simulation: Connection successful");
    return ESP_OK;
}

// Method for real-time Wi-Fi details update via NVS
void wifi_manager_update_credentials(const char *ssid, const char *password) {
    nvs_handle_t nvs_handle;
    nvs_open("credentials", NVS_READWRITE, &nvs_handle);
    nvs_set_str(nvs_handle, "wifi_ssid", ssid);
    nvs_set_str(nvs_handle, "wifi_password", password);
    nvs_commit(nvs_handle);
    nvs_close(nvs_handle);
    ESP_LOGI(TAG, "Wi-Fi credentials updated. New SSID: %s", ssid);
}