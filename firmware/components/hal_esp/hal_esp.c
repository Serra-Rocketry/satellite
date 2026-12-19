#include "hal_esp.h"

#include <stddef.h>

#include "esp_log.h"

static const char *TAG = "hal_esp";

static helike_hal_err_t _hal_esp_init(void *ctx)
{
    (void)ctx;
    ESP_LOGI(TAG, "HAL ESP32-S3 inicializada (drivers pendentes A1.3-A1.6)");
    return HELIKE_HAL_OK;
}

static helike_hal_err_t _hal_esp_read_baro(void *ctx, float *pressure_kpa)
{
    (void)ctx;
    (void)pressure_kpa;
    return HELIKE_HAL_ERR_UNAVAILABLE;
}

static helike_hal_err_t _hal_esp_read_imu(void *ctx, float *accel_g)
{
    (void)ctx;
    (void)accel_g;
    return HELIKE_HAL_ERR_UNAVAILABLE;
}

static helike_hal_err_t _hal_esp_read_gps_vz(void *ctx, float *vz_ms)
{
    (void)ctx;
    (void)vz_ms;
    return HELIKE_HAL_ERR_UNAVAILABLE;
}

static const helike_hal_ops_t _ops = {
    .init = _hal_esp_init,
    .read_baro = _hal_esp_read_baro,
    .read_imu = _hal_esp_read_imu,
    .read_gps_vz = _hal_esp_read_gps_vz,
};

static const helike_hal_t _instance = {
    .ops = &_ops,
    .ctx = NULL,
};

const helike_hal_t *hal_esp_instance(void)
{
    return &_instance;
}
