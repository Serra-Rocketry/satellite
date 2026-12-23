#include "helike_hal_mock.h"

#include <stddef.h>

#define HELIKE_MOCK_PRESSURE_KPA 101.325f
#define HELIKE_MOCK_ACCEL_G 1.0f
#define HELIKE_MOCK_VZ_MS -0.2f

typedef struct {
    helike_hal_mock_config_t cfg;
    int initialized;
} helike_hal_mock_ctx_t;

static helike_hal_mock_ctx_t _ctx;

static helike_hal_err_t _mock_init(void *ctx)
{
    if (ctx == NULL) {
        return HELIKE_HAL_ERR_INVALID_ARG;
    }
    helike_hal_mock_ctx_t *mock = (helike_hal_mock_ctx_t *)ctx;
    mock->initialized = 1;
    return HELIKE_HAL_OK;
}

static helike_hal_err_t _mock_read_baro(void *ctx, float *pressure_kpa)
{
    helike_hal_mock_ctx_t *mock = (helike_hal_mock_ctx_t *)ctx;
    if (mock == NULL || pressure_kpa == NULL) {
        return HELIKE_HAL_ERR_INVALID_ARG;
    }
    if (mock->cfg.baro_err != HELIKE_HAL_OK) {
        return mock->cfg.baro_err;
    }
    if (!mock->initialized) {
        return HELIKE_HAL_ERR_NOT_INIT;
    }
    *pressure_kpa = mock->cfg.pressure_kpa;
    return HELIKE_HAL_OK;
}

static helike_hal_err_t _mock_read_imu(void *ctx, float *accel_g)
{
    helike_hal_mock_ctx_t *mock = (helike_hal_mock_ctx_t *)ctx;
    if (mock == NULL || accel_g == NULL) {
        return HELIKE_HAL_ERR_INVALID_ARG;
    }
    if (mock->cfg.imu_err != HELIKE_HAL_OK) {
        return mock->cfg.imu_err;
    }
    if (!mock->initialized) {
        return HELIKE_HAL_ERR_NOT_INIT;
    }
    *accel_g = mock->cfg.accel_g;
    return HELIKE_HAL_OK;
}

static helike_hal_err_t _mock_read_gps_vz(void *ctx, float *vz_ms)
{
    helike_hal_mock_ctx_t *mock = (helike_hal_mock_ctx_t *)ctx;
    if (mock == NULL || vz_ms == NULL) {
        return HELIKE_HAL_ERR_INVALID_ARG;
    }
    if (mock->cfg.gps_err != HELIKE_HAL_OK) {
        return mock->cfg.gps_err;
    }
    if (!mock->initialized) {
        return HELIKE_HAL_ERR_NOT_INIT;
    }
    *vz_ms = mock->cfg.vz_ms;
    return HELIKE_HAL_OK;
}

static const helike_hal_ops_t _ops = {
    .init = _mock_init,
    .read_baro = _mock_read_baro,
    .read_imu = _mock_read_imu,
    .read_gps_vz = _mock_read_gps_vz,
};

static helike_hal_t _instance = {
    .ops = &_ops,
    .ctx = &_ctx,
};

void helike_hal_mock_reset(void)
{
    _ctx.cfg.pressure_kpa = HELIKE_MOCK_PRESSURE_KPA;
    _ctx.cfg.accel_g = HELIKE_MOCK_ACCEL_G;
    _ctx.cfg.vz_ms = HELIKE_MOCK_VZ_MS;
    _ctx.cfg.baro_err = HELIKE_HAL_OK;
    _ctx.cfg.imu_err = HELIKE_HAL_OK;
    _ctx.cfg.gps_err = HELIKE_HAL_OK;
    _ctx.initialized = 0;
}

void helike_hal_mock_configure(const helike_hal_mock_config_t *config)
{
    if (config == NULL) {
        return;
    }
    _ctx.cfg = *config;
}

const helike_hal_t *helike_hal_mock_instance(void)
{
    return &_instance;
}
