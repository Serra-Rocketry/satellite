#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Amostra bruta dos sensores usada na validação e no filtro. */
typedef struct {
    float pressure_kpa;
    float accel_g;
    float vz_ms;
} helike_raw_sample_t;

/** Valida pressão barométrica (30–120 kPa, finita). */
bool helike_validate_pressure(float pressure_kpa);

/** Valida aceleração (|a| < 20 g, finita). */
bool helike_validate_accel(float accel_g);

/** Valida velocidade vertical (|vz| < 200 m/s, finita). */
bool helike_validate_vz(float vz_ms);

/** Valida todos os campos de uma amostra bruta. */
bool helike_validate_sample(const helike_raw_sample_t *sample);

#ifdef __cplusplus
}
#endif
