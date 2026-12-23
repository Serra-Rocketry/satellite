#include "helike_vz_filter.h"

#include <stddef.h>

static bool _ops_validos(const helike_vz_filter_ops_t *ops)
{
    return ops != NULL && ops->init != NULL && ops->update != NULL;
}

bool helike_vz_filter_init(helike_vz_filter_t *filter)
{
    if (filter == NULL || filter->ctx == NULL ||
        !_ops_validos(filter->ops)) {
        return false;
    }
    return filter->ops->init(filter->ctx);
}

bool helike_vz_filter_update(helike_vz_filter_t *filter, float sample,
                             uint32_t dt_ms, float *filtered_ms)
{
    if (filter == NULL || filter->ctx == NULL ||
        !_ops_validos(filter->ops) || filtered_ms == NULL) {
        return false;
    }
    return filter->ops->update(filter->ctx, sample, dt_ms, filtered_ms);
}

void helike_vz_filter_reset(helike_vz_filter_t *filter)
{
    if (filter == NULL || filter->ctx == NULL ||
        !_ops_validos(filter->ops)) {
        return;
    }
    if (filter->ops->reset != NULL) {
        filter->ops->reset(filter->ctx);
    }
}

const char *helike_vz_filter_name(const helike_vz_filter_t *filter)
{
    if (filter == NULL || filter->ops == NULL ||
        filter->ops->name == NULL) {
        return "unknown";
    }
    return filter->ops->name;
}
