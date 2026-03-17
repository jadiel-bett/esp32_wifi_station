idf_component_register(
    SRCS "charger_logic.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_timer esp_driver_gpio log
)
