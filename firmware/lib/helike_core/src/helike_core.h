#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "helike_descent.h"
#include "helike_validation.h"
#include "helike_vz_filter.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Último estado válido mantido pelo núcleo. */
typedef struct {
    bool has_valid;
    float pressure_kpa;
    float altitude_m;
    float accel_g;
    float vz_filtered_ms;
    bool descent;
} helike_core_state_t;

typedef struct {
    helike_vz_filter_t vz_filter;
    helike_descent_t descent;
    helike_core_state_t state;
    uint32_t valid_samples;
    uint32_t invalid_samples;
} helike_core_t;

typedef struct {
    bool accepted;
    helike_core_state_t state;
} helike_core_result_t;

/**
 * Inicializa o núcleo com o filtro de vz escolhido pelo chamador.
 *
 * O handle deve referenciar ops e contexto estáticos válidos; retorna false
 * em argumentos inválidos ou falha de inicialização do filtro.
 */
bool helike_core_init(helike_core_t *core, helike_vz_filter_t vz_filter);

/**
 * Processa uma amostra bruta.
 *
 * Amostra inválida é descartada, incrementa invalid_samples e mantém o
 * último estado válido (TC-201). Amostra válida atualiza altitude, filtro de
 * vz e latch de descida (TC-200/TC-102).
 */
bool helike_core_process(helike_core_t *core,
                         const helike_raw_sample_t *raw, uint32_t dt_ms,
                         helike_core_result_t *result);

#ifdef __cplusplus
}
#endif
