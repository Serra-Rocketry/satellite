#include "helike_core.h"

#include <stddef.h>

#include "helike_atmos.h"

bool helike_core_init(helike_core_t *core, helike_vz_filter_t vz_filter)
{
    if (core == NULL) {
        return false;
    }
    helike_descent_init(&core->descent);
    core->state.has_valid = false;
    core->state.pressure_kpa = 0.0f;
    core->state.altitude_m = 0.0f;
    core->state.accel_g = 0.0f;
    core->state.vz_filtered_ms = 0.0f;
    core->state.descent = false;
    core->valid_samples = 0U;
    core->invalid_samples = 0U;
    core->vz_filter = vz_filter;
    if (!helike_vz_filter_init(&core->vz_filter)) {
        core->vz_filter.ops = NULL;
        core->vz_filter.ctx = NULL;
        return false;
    }
    return true;
}

static void _preencher_resultado(helike_core_t *core, bool accepted,
                                 helike_core_result_t *result)
{
    core->state.descent = helike_descent_latched(&core->descent);
    if (result != NULL) {
        result->accepted = accepted;
        result->state = core->state;
    }
}

bool helike_core_process(helike_core_t *core,
                         const helike_raw_sample_t *raw, uint32_t dt_ms,
                         helike_core_result_t *result)
{
    if (core == NULL) {
        return false;
    }

    if (raw == NULL || !helike_validate_sample(raw)) {
        core->invalid_samples++;
        _preencher_resultado(core, false, result);
        return false;
    }

    float altitude_m = 0.0f;
    if (!helike_pressure_to_altitude_m(raw->pressure_kpa, &altitude_m)) {
        core->invalid_samples++;
        _preencher_resultado(core, false, result);
        return false;
    }

    core->state.has_valid = true;
    core->state.pressure_kpa = raw->pressure_kpa;
    core->state.altitude_m = altitude_m;
    core->state.accel_g = raw->accel_g;

    float vz_filtered_ms = core->state.vz_filtered_ms;
    (void)helike_vz_filter_update(&core->vz_filter, raw->vz_ms, dt_ms,
                                  &vz_filtered_ms);
    core->state.vz_filtered_ms = vz_filtered_ms;
    (void)helike_descent_update(&core->descent, altitude_m,
                                core->state.vz_filtered_ms);

    core->valid_samples++;
    _preencher_resultado(core, true, result);
    return true;
}
