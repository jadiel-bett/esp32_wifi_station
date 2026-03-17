#include "charger_logic.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_log.h"

#define LED_R_GPIO 25
#define LED_G_GPIO 26
#define LED_B_GPIO 27

static const char *TAG = "CHARGER_LOGIC";
static charge_state_t current_state = STATE_IDLE;
static esp_timer_handle_t fault_timer;

static void fault_timer_callback(void* arg) {
    static bool led_on = false;
    led_on = !led_on;
    gpio_set_level(LED_R_GPIO, led_on);
}

void charger_logic_init(void) {
    // Initialize GPIOs for RGB LED
    gpio_reset_pin(LED_R_GPIO);
    gpio_set_direction(LED_R_GPIO, GPIO_MODE_OUTPUT);
    gpio_reset_pin(LED_G_GPIO);
    gpio_set_direction(LED_G_GPIO, GPIO_MODE_OUTPUT);
    gpio_reset_pin(LED_B_GPIO);
    gpio_set_direction(LED_B_GPIO, GPIO_MODE_OUTPUT);


    const esp_timer_create_args_t timer_args = {
        .callback = &fault_timer_callback,
        .name = "fault_blink"
    };
    esp_timer_create(&timer_args, &fault_timer);
}

void charger_set_state(charge_state_t new_state) {
    ESP_LOGI(TAG, "Transitioning state to %d", new_state);
    current_state = new_state;

    esp_timer_stop(fault_timer);
    gpio_set_level(LED_R_GPIO, 0);
    gpio_set_level(LED_G_GPIO, (new_state == STATE_CHARGING));
    gpio_set_level(LED_B_GPIO, (new_state == STATE_IDLE));

    if (new_state == STATE_FAULT) {
        esp_timer_start_periodic(fault_timer, 250000); // 2Hz blink (500ms period / 2) [cite: 33]
    }
}

charge_state_t charger_get_state(void) { return current_state; }