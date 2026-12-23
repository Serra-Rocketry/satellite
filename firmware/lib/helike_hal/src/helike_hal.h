#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/** Códigos de retorno da HAL de sensores. */
typedef enum {
    HELIKE_HAL_OK = 0,
    HELIKE_HAL_ERR_NOT_INIT,
    HELIKE_HAL_ERR_UNAVAILABLE,
    HELIKE_HAL_ERR_INVALID_ARG,
} helike_hal_err_t;

/** Operações de hardware usadas pelo firmware do satélite. */
typedef struct {
    helike_hal_err_t (*init)(void *ctx);
    helike_hal_err_t (*read_baro)(void *ctx, float *pressure_kpa);
    helike_hal_err_t (*read_imu)(void *ctx, float *accel_g);
    helike_hal_err_t (*read_gps_vz)(void *ctx, float *vz_ms);
} helike_hal_ops_t;

typedef struct {
    const helike_hal_ops_t *ops;
    void *ctx;
} helike_hal_t;

helike_hal_err_t helike_hal_init(const helike_hal_t *hal);
helike_hal_err_t helike_hal_read_baro(const helike_hal_t *hal,
                                      float *pressure_kpa);
helike_hal_err_t helike_hal_read_imu(const helike_hal_t *hal, float *accel_g);
helike_hal_err_t helike_hal_read_gps_vz(const helike_hal_t *hal, float *vz_ms);

#ifdef __cplusplus
}
#endif
