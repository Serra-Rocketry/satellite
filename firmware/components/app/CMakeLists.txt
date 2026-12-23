idf_component_register(
    SRCS "app.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_common log esp_timer hal_esp helike_core helike_hal
)
