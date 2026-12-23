#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Latch de fase DESCENT: uma vez confirmado vz negativo, permanece em descida. */
typedef struct {
    bool latched;
    float last_altitude_m;
} helike_descent_t;

void helike_descent_init(helike_descent_t *descent);

/**
 * Atualiza o estado de descida com altitude e vz (já filtrados).
 *
 * Entra em DESCENT apenas com vz finito abaixo do limiar negativo; NaN/Inf
 * ou leituras não negativas não disparam o latch. Depois de latcheado, o
 * estado permanece DESCENT mesmo diante de amostras inválidas.
 */
bool helike_descent_update(helike_descent_t *descent, float altitude_m,
                           float vz_ms);

bool helike_descent_latched(const helike_descent_t *descent);

#ifdef __cplusplus
}
#endif
