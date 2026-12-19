#include "app.h"

#include <math.h>
#include <stdbool.h>
#include <stdint.h>

#include "esp_log.h"
#include "esp_timer.h"
#include "sdkconfig.h"

#include "helike_core.h"
#include "helike_ema.h"
#include "helike_hal.h"
#include "helike_hal_mock.h"
#if CONFIG_HELIKE_APP_HAL_BACKEND_ESP
#include "hal_esp.h"
#endif

#if CONFIG_HELIKE_APP_TX_MAX_HZ > 1
#error "D2: TX acima de 1 Hz bloqueada até recalcular SF/CR (A2.4/A2.5)"
#endif

static const char *TAG = "helii_app";
static bool _iniciado;
static helike_core_t _core;
static helike_ema_t _ema; /* Beta: trocar pelo filtro Kalman e ligar ao core */
static helike_hal_t _hal;
static uint32_t _ultimo_ms;
static uint32_t _passos;

static uint32_t _uptime_ms(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000);
}

static esp_err_t _selecionar_hal(void)
{
#if CONFIG_HELIKE_APP_HAL_BACKEND_ESP
    const helike_hal_t *instancia = hal_esp_instance();
#else
    helike_hal_mock_reset();
    const helike_hal_t *instancia = helike_hal_mock_instance();
#endif
    if (instancia == NULL) {
        return ESP_FAIL;
    }
    _hal = *instancia;
    return ESP_OK;
}

static void _ler_sensores(helike_raw_sample_t *raw)
{
    raw->pressure_kpa = NAN;
    raw->accel_g = NAN;
    raw->vz_ms = NAN;

    helike_hal_err_t err = helike_hal_read_baro(&_hal, &raw->pressure_kpa);
    if (err != HELIKE_HAL_OK) {
        ESP_LOGW(TAG, "falha ao ler barômetro: %d", (int)err);
        raw->pressure_kpa = NAN;
    }

    err = helike_hal_read_imu(&_hal, &raw->accel_g);
    if (err != HELIKE_HAL_OK) {
        ESP_LOGW(TAG, "falha ao ler IMU: %d", (int)err);
        raw->accel_g = NAN;
    }

    err = helike_hal_read_gps_vz(&_hal, &raw->vz_ms);
    if (err != HELIKE_HAL_OK) {
        ESP_LOGW(TAG, "falha ao ler vz do GPS: %d", (int)err);
        raw->vz_ms = NAN;
    }
}

esp_err_t helike_app_init(void)
{
    if (_iniciado) {
        ESP_LOGW(TAG, "app já inicializado");
        return ESP_ERR_INVALID_STATE;
    }

    const esp_err_t selecao = _selecionar_hal();
    if (selecao != ESP_OK) {
        return selecao;
    }

    const helike_hal_err_t hal_err = helike_hal_init(&_hal);
    if (hal_err != HELIKE_HAL_OK) {
        ESP_LOGE(TAG, "falha ao inicializar HAL: %d", (int)hal_err);
        return ESP_FAIL;
    }

    if (!helike_core_init(&_core, helike_ema_filter(&_ema))) {
        ESP_LOGE(TAG, "falha ao inicializar núcleo/filtro de vz");
        return ESP_FAIL;
    }
    _ultimo_ms = _uptime_ms();
    _passos = 0U;
    _iniciado = true;

    ESP_LOGI(TAG,
             "Helike II: loop=%d Hz, tx_max=%d Hz, backend=%s, filtro=%s",
             CONFIG_HELIKE_APP_LOOP_HZ, CONFIG_HELIKE_APP_TX_MAX_HZ,
#if CONFIG_HELIKE_APP_HAL_BACKEND_ESP
             "esp",
#else
             "mock",
#endif
             helike_vz_filter_name(&_core.vz_filter)
    );
    return ESP_OK;
}

void helike_app_step(void)
{
    if (!_iniciado) {
        ESP_LOGW(TAG, "passo ignorado: app não inicializado");
        return;
    }

    const uint32_t agora_ms = _uptime_ms();
    int32_t dt_ms = (int32_t)(agora_ms - _ultimo_ms);
    _ultimo_ms = agora_ms;
    if (dt_ms < 0) {
        dt_ms = 0;
    }

    helike_raw_sample_t raw = {0};
    _ler_sensores(&raw);

    helike_core_result_t result = {0};
    const bool accepted =
        helike_core_process(&_core, &raw, (uint32_t)dt_ms, &result);

    const int32_t esperado_ms = 1000 / CONFIG_HELIKE_APP_LOOP_HZ;
    int32_t jitter_ms = dt_ms - esperado_ms;
    if (jitter_ms < 0) {
        jitter_ms = -jitter_ms;
    }

    ESP_LOGI(TAG,
             "passo=%lu t=%lu ms dt=%ld ms jitter=%ld ms accept=%d valid=%d "
             "desc=%d p=%.3f kPa alt=%.1f m a=%.2f g vz_filt=%.2f m/s",
             (unsigned long)_passos, (unsigned long)agora_ms, (long)dt_ms,
             (long)jitter_ms, accepted ? 1 : 0,
             result.state.has_valid ? 1 : 0, result.state.descent ? 1 : 0,
             (double)result.state.pressure_kpa,
             (double)result.state.altitude_m, (double)result.state.accel_g,
             (double)result.state.vz_filtered_ms);
    _passos++;
}
