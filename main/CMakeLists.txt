idf_component_register(SRCS "main.c" "station_example_main.c"
                    PRIV_REQUIRES esp_wifi nvs_flash mqtt json esp_driver_gpio esp_event tcp_transport wifi_manager charger_logic
                    INCLUDE_DIRS ".")
