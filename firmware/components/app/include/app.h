#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Inicializa o subsistema principal do Helike II.
 *
 * @return ESP_OK em caso de sucesso; ESP_ERR_INVALID_STATE se já iniciado.
 */
esp_err_t helike_app_init(void);

/**
 * @brief Executa um ciclo do loop principal.
 *
 * Chamada periodicamente pela tarefa principal na taxa configurada em
 * CONFIG_HELIKE_APP_LOOP_HZ.
 */
void helike_app_step(void);

#ifdef __cplusplus
}
#endif
