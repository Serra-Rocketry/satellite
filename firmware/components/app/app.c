#include "app.h"

#include <stdbool.h>

#include "esp_log.h"
#include "sdkconfig.h"

static const char *TAG = "helii_app";
static bool _iniciado;

esp_err_t helike_app_init(void)
{
    if (_iniciado) {
        ESP_LOGW(TAG, "app já inicializado");
        return ESP_ERR_INVALID_STATE;
    }

    ESP_LOGI(TAG, "Helike II: loop=%d Hz, tx_max=%d Hz",
             CONFIG_HELIKE_APP_LOOP_HZ, CONFIG_HELIKE_APP_TX_MAX_HZ);
    _iniciado = true;
    return ESP_OK;
}

void helike_app_step(void)
{
    if (!_iniciado) {
        ESP_LOGW(TAG, "passo ignorado: app não inicializado");
        return;
    }

    ESP_LOGD(TAG, "passo do loop");
}
