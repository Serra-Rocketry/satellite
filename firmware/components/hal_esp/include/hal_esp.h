#pragma once

#include "helike_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * HAL do ESP32-S3 para o Alpha.
 *
 * O esqueleto de inicialização existe; os drivers reais entram em A1.3–A1.6.
 * Até lá, as leituras retornam HELIKE_HAL_ERR_UNAVAILABLE e o núcleo mantém o
 * último valor válido.
 */
const helike_hal_t *hal_esp_instance(void);

#ifdef __cplusplus
}
#endif
