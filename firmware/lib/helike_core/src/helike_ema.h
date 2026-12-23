#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "helike_vz_filter.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Filtro EMA de velocidade vertical (α = 0,4, vetor Helike I). */
typedef struct {
    bool initialized;
    float value;
} helike_ema_t;

void helike_ema_init(helike_ema_t *ema);

/**
 * Atualiza o filtro com uma amostra de vz e intervalo dt em ms.
 *
 * Amostras não finitas ou fora da faixa |vz| < 200 m/s retornam false sem
 * alterar o valor. dt = 0 também ignora a atualização, exceto na primeira
 * amostra, que apenas inicializa o filtro.
 */
bool helike_ema_update(helike_ema_t *ema, float sample, uint32_t dt_ms);

/**
 * Cria o handle de filtro compatível com helike_vz_filter_t usando o EMA em
 * armazenamento estático do chamador.
 */
helike_vz_filter_t helike_ema_filter(helike_ema_t *ema_storage);

#ifdef __cplusplus
}
#endif
