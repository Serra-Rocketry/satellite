#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Interface de filtro de velocidade vertical (vz) do núcleo.
 *
 * O núcleo depende apenas desta interface; o EMA é uma implementação. Para a
 * Beta, um Kalman implementa as mesmas operações e é ligado ao núcleo sem
 * alterar HAL, app ou a lógica de validação/descida.
 */
typedef struct {
    /** Nome curto para logs/diagnóstico (ex.: "ema", "kalman"). */
    const char *name;
    /** Inicializa o estado no contexto (estático, sem alocação dinâmica). */
    bool (*init)(void *ctx);
    /**
     * Atualiza o filtro com sample (m/s) e dt_ms.
     *
     * Retorna true quando a amostra foi aceita/atualizou o estado; em dt=0 ou
     * amostra rejeitada retorna false e, se houver estado válido, pode
     * devolver o último valor filtrado em filtered_ms.
     */
    bool (*update)(void *ctx, float sample, uint32_t dt_ms,
                   float *filtered_ms);
    /** Reinicia o estado, preservando a configuração do contexto. */
    void (*reset)(void *ctx);
} helike_vz_filter_ops_t;

/** Handle de filtro: operações + contexto estático do chamador. */
typedef struct {
    const helike_vz_filter_ops_t *ops;
    void *ctx;
} helike_vz_filter_t;

/** Valida o handle e executa ops->init. */
bool helike_vz_filter_init(helike_vz_filter_t *filter);

/** Valida o handle e executa ops->update. */
bool helike_vz_filter_update(helike_vz_filter_t *filter, float sample,
                             uint32_t dt_ms, float *filtered_ms);

/** Executa ops->reset, se definido. */
void helike_vz_filter_reset(helike_vz_filter_t *filter);

/** Nome do filtro (ou "unknown" para handle inválido). */
const char *helike_vz_filter_name(const helike_vz_filter_t *filter);

#ifdef __cplusplus
}
#endif
