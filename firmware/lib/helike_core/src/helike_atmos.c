#include "helike_atmos.h"

#include <math.h>
#include <stddef.h>

#include "helike_config.h"
#include "helike_validation.h"

bool helike_pressure_to_altitude_m(float pressure_kpa, float *altitude_m)
{
    if (altitude_m == NULL || !helike_validate_pressure(pressure_kpa)) {
        return false;
    }

    const float ratio = pressure_kpa / HELIKE_SEA_LEVEL_PRESSURE_KPA;
    *altitude_m = HELIKE_ALTITUDE_SCALE_M *
                  (1.0f - powf(ratio, HELIKE_ALTITUDE_EXPONENT));
    return isfinite(*altitude_m);
}
