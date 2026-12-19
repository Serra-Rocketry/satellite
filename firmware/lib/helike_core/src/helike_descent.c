#include "helike_descent.h"

#include <math.h>
#include <stddef.h>

#include "helike_config.h"

void helike_descent_init(helike_descent_t *descent)
{
    if (descent == NULL) {
        return;
    }
    descent->latched = false;
    descent->last_altitude_m = 0.0f;
}

bool helike_descent_update(helike_descent_t *descent, float altitude_m,
                           float vz_ms)
{
    if (descent == NULL) {
        return false;
    }

    if (descent->latched) {
        return true;
    }

    if (!isfinite(altitude_m) || !isfinite(vz_ms)) {
        return false;
    }

    descent->last_altitude_m = altitude_m;
    if (vz_ms < HELIKE_DESCENT_VZ_THRESHOLD_MS) {
        descent->latched = true;
    }
    return descent->latched;
}

bool helike_descent_latched(const helike_descent_t *descent)
{
    return descent != NULL && descent->latched;
}
