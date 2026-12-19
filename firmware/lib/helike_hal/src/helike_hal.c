#include "helike_hal.h"

#include <stddef.h>

static helike_hal_err_t _validar_hal(const helike_hal_t *hal)
{
    if (hal == NULL || hal->ops == NULL) {
        return HELIKE_HAL_ERR_INVALID_ARG;
    }
    return HELIKE_HAL_OK;
}

helike_hal_err_t helike_hal_init(const helike_hal_t *hal)
{
    const helike_hal_err_t err = _validar_hal(hal);
    if (err != HELIKE_HAL_OK) {
        return err;
    }
    if (hal->ops->init == NULL) {
        return HELIKE_HAL_ERR_NOT_INIT;
    }
    return hal->ops->init(hal->ctx);
}

helike_hal_err_t helike_hal_read_baro(const helike_hal_t *hal,
                                      float *pressure_kpa)
{
    const helike_hal_err_t err = _validar_hal(hal);
    if (err != HELIKE_HAL_OK) {
        return err;
    }
    if (pressure_kpa == NULL || hal->ops->read_baro == NULL) {
        return HELIKE_HAL_ERR_INVALID_ARG;
    }
    return hal->ops->read_baro(hal->ctx, pressure_kpa);
}

helike_hal_err_t helike_hal_read_imu(const helike_hal_t *hal, float *accel_g)
{
    const helike_hal_err_t err = _validar_hal(hal);
    if (err != HELIKE_HAL_OK) {
        return err;
    }
    if (accel_g == NULL || hal->ops->read_imu == NULL) {
        return HELIKE_HAL_ERR_INVALID_ARG;
    }
    return hal->ops->read_imu(hal->ctx, accel_g);
}

helike_hal_err_t helike_hal_read_gps_vz(const helike_hal_t *hal, float *vz_ms)
{
    const helike_hal_err_t err = _validar_hal(hal);
    if (err != HELIKE_HAL_OK) {
        return err;
    }
    if (vz_ms == NULL || hal->ops->read_gps_vz == NULL) {
        return HELIKE_HAL_ERR_INVALID_ARG;
    }
    return hal->ops->read_gps_vz(hal->ctx, vz_ms);
}
