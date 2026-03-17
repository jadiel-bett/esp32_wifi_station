#pragma once

typedef enum {
    STATE_IDLE,
    STATE_CHARGING,
    STATE_FAULT
} charge_state_t;

void charger_logic_init(void);
void charger_set_state(charge_state_t new_state);
charge_state_t charger_get_state(void);