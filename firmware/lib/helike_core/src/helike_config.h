#pragma once

/* Limites e constantes da cadeia de cálculo do Helike II (A1.x/Alpha). */

#define HELIKE_PRESSURE_MIN_KPA 30.0f
#define HELIKE_PRESSURE_MAX_KPA 120.0f
#define HELIKE_VZ_ABS_MAX_MS 200.0f
#define HELIKE_ACCEL_ABS_MAX_G 20.0f

#define HELIKE_EMA_ALPHA 0.4f
#define HELIKE_DESCENT_VZ_THRESHOLD_MS -0.5f

#define HELIKE_SEA_LEVEL_PRESSURE_KPA 101.325f
#define HELIKE_ALTITUDE_SCALE_M 44330.0f
#define HELIKE_ALTITUDE_EXPONENT 0.1903f
