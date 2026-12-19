#include "app.h"

#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"

static const char *TAG = "main";

void app_main(void)
{
    esp_err_t err = helike_app_init();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "falha ao iniciar o app: %s", esp_err_to_name(err));
        return;
    }

    const TickType_t periodo = pdMS_TO_TICKS(1000U / CONFIG_HELIKE_APP_LOOP_HZ);
    TickType_t ultimo_despertar = xTaskGetTickCount();

    for (;;) {
        vTaskDelayUntil(&ultimo_despertar, periodo);
        helike_app_step();
    }
}
