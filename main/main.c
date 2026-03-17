#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "mqtt_client.h"
#include "cJSON.h"
#include "wifi_manager.h"
#include "charger_logic.h"
#include "esp_log.h"
#include <stdlib.h>


static QueueHandle_t state_queue; // Queue for state changes
static esp_mqtt_client_handle_t mqtt_client;

void mqtt_task(void *pvParameters) {
    while (1) {
        // Create JSON payload
        cJSON *payload = cJSON_CreateObject();
        cJSON_AddStringToObject(payload, "device_id", CONFIG_CHAJI_DEVICE_ID);
        cJSON_AddNumberToObject(payload, "uptime_s", xTaskGetTickCount() * portTICK_PERIOD_MS / 1000);
        cJSON_AddNumberToObject(payload, "voltage_V", 220 + (rand() % 20)); // Random walk
        
        charge_state_t current_state = charger_get_state();
        cJSON_AddStringToObject(payload, "charge_state", current_state == STATE_CHARGING ? "CHARGING" : (current_state == STATE_FAULT ? "FAULT" : "IDLE"));

        char *json_str = cJSON_PrintUnformatted(payload);
        esp_mqtt_client_publish(mqtt_client, "chaji/charger/" CONFIG_CHAJI_DEVICE_ID "/status", json_str, 0, 1, 0);
        
        cJSON_Delete(payload);
        free(json_str);
        vTaskDelay(pdMS_TO_TICKS(5000)); // Every 5 seconds
        
    }
}
void app_main(void) {
    state_queue = xQueueCreate(10, sizeof(charge_state_t));
    wifi_manager_init();
    charger_logic_init();

    esp_mqtt_client_config_t mqtt_cfg = { .broker.address.uri = CONFIG_MQTT_BROKER_URL };
    mqtt_client = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_start(mqtt_client);

    xTaskCreate(mqtt_task, "telemetry", 4096, NULL, 5, NULL);
}