#pragma once

#include "helike_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Valores e falhas injetáveis do backend mock (Alpha virtual / testes host). */
typedef struct {
    float pressure_kpa;
    float accel_g;
    float vz_ms;
    helike_hal_err_t baro_err;
    helike_hal_err_t imu_err;
    helike_hal_err_t gps_err;
} helike_hal_mock_config_t;

/** Restaura o mock para os valores padrão válidos e sem falhas. */
void helike_hal_mock_reset(void);

/** Configura valores/falhas; campos NULL mantêm o valor atual. */
void helike_hal_mock_configure(const helike_hal_mock_config_t *config);

/** Instância estática da HAL mock (sem alocação dinâmica). */
const helike_hal_t *helike_hal_mock_instance(void);

#ifdef __cplusplus
}
#endif
