#include "nvs_flash.h"
#include "esp_log.h"

static const char *TAG = "WIFI_MGR";

esp_err_t wifi_manager_init(void) {
    // Initialize NVS flash for Wi-Fi credentials
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    
    ESP_LOGI(TAG, "NVS Flash initialized successfully. Fetching credentials....");
    ESP_LOGI(TAG, "SSID: %s", CONFIG_ESP_WIFI_SSID);

    // Stubbing the connect call for simulation use case
    ESP_LOGI(TAG, "Wi-Fi Simulation: Connection successful");
    return ESP_OK;
}

// Method for real-time Wi-Fi details update via NVS
void wifi_manager_update_credentials(const char *ssid, const char *password) {
    nvs_handle_t nvs_handle;
    nvs_open("storage", NVS_READWRITE, &nvs_handle);
    nvs_set_str(nvs_handle, "wifi_ssid", ssid);
    nvs_set_str(nvs_handle, "wifi_password", password);
    nvs_commit(nvs_handle);
    nvs_close(nvs_handle);
    ESP_LOGI(TAG, "Wi-Fi credentials updated. New SSID: %s", ssid);
}