#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Converte pressão barométrica (kPa) em altitude relativa ao nível do mar (m).
 *
 * Retorna false para ponteiro nulo ou pressão fora da faixa validada.
 */
bool helike_pressure_to_altitude_m(float pressure_kpa, float *altitude_m);

#ifdef __cplusplus
}
#endif
