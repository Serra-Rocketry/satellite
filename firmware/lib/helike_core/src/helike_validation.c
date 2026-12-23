#include "helike_validation.h"

#include <math.h>
#include <stddef.h>

#include "helike_config.h"

bool helike_validate_pressure(float pressure_kpa)
{
    return isfinite(pressure_kpa) &&
           pressure_kpa >= HELIKE_PRESSURE_MIN_KPA &&
           pressure_kpa <= HELIKE_PRESSURE_MAX_KPA;
}

bool helike_validate_accel(float accel_g)
{
    return isfinite(accel_g) && fabsf(accel_g) < HELIKE_ACCEL_ABS_MAX_G;
}

bool helike_validate_vz(float vz_ms)
{
    return isfinite(vz_ms) && fabsf(vz_ms) < HELIKE_VZ_ABS_MAX_MS;
}

bool helike_validate_sample(const helike_raw_sample_t *sample)
{
    if (sample == NULL) {
        return false;
    }
    return helike_validate_pressure(sample->pressure_kpa) &&
           helike_validate_accel(sample->accel_g) &&
           helike_validate_vz(sample->vz_ms);
}
