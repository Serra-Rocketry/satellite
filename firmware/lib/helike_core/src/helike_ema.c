#include "helike_ema.h"

#include <math.h>
#include <stddef.h>

#include "helike_config.h"
#include "helike_validation.h"
#include "helike_vz_filter.h"

void helike_ema_init(helike_ema_t *ema)
{
    if (ema == NULL) {
        return;
    }
    ema->initialized = false;
    ema->value = 0.0f;
}

bool helike_ema_update(helike_ema_t *ema, float sample, uint32_t dt_ms)
{
    if (ema == NULL || !helike_validate_vz(sample)) {
        return false;
    }

    if (!ema->initialized) {
        ema->initialized = true;
        ema->value = sample;
        return true;
    }

    if (dt_ms == 0U) {
        return false;
    }

    ema->value = HELIKE_EMA_ALPHA * sample +
                 (1.0f - HELIKE_EMA_ALPHA) * ema->value;
    return isfinite(ema->value);
}

static bool _ema_ops_init(void *ctx)
{
    if (ctx == NULL) {
        return false;
    }
    helike_ema_init((helike_ema_t *)ctx);
    return true;
}

static bool _ema_ops_update(void *ctx, float sample, uint32_t dt_ms,
                            float *filtered_ms)
{
    if (ctx == NULL || filtered_ms == NULL) {
        return false;
    }
    helike_ema_t *ema = (helike_ema_t *)ctx;
    const bool updated = helike_ema_update(ema, sample, dt_ms);
    if (!ema->initialized || !isfinite(ema->value)) {
        return false;
    }
    *filtered_ms = ema->value;
    return updated;
}

static void _ema_ops_reset(void *ctx)
{
    if (ctx != NULL) {
        helike_ema_init((helike_ema_t *)ctx);
    }
}

static const helike_vz_filter_ops_t _ema_ops = {
    .name = "ema",
    .init = _ema_ops_init,
    .update = _ema_ops_update,
    .reset = _ema_ops_reset,
};

helike_vz_filter_t helike_ema_filter(helike_ema_t *ema_storage)
{
    helike_vz_filter_t filter = {
        .ops = &_ema_ops,
        .ctx = ema_storage,
    };
    return filter;
}
