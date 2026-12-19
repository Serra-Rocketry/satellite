#include <unity.h>

#include "helike_hal_mock.h"

void setUp(void)
{
    helike_hal_mock_reset();
}

void tearDown(void)
{
}

static void test_mock_requires_init(void)
{
    const helike_hal_t *hal = helike_hal_mock_instance();
    TEST_ASSERT_NOT_NULL(hal);
    TEST_ASSERT_NOT_NULL(hal->ops);

    float pressure = -1.0f;
    TEST_ASSERT_EQUAL(HELIKE_HAL_ERR_NOT_INIT,
                      helike_hal_read_baro(hal, &pressure));

    TEST_ASSERT_EQUAL(HELIKE_HAL_OK, helike_hal_init(hal));
    TEST_ASSERT_EQUAL(HELIKE_HAL_OK, helike_hal_read_baro(hal, &pressure));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 101.325f, pressure);
}

static void test_mock_defaults_and_injected_faults(void)
{
    helike_hal_mock_reset();
    const helike_hal_t *hal = helike_hal_mock_instance();
    TEST_ASSERT_EQUAL(HELIKE_HAL_OK, helike_hal_init(hal));

    float accel = 0.0f;
    float vz = 0.0f;
    TEST_ASSERT_EQUAL(HELIKE_HAL_OK, helike_hal_read_imu(hal, &accel));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 1.0f, accel);
    TEST_ASSERT_EQUAL(HELIKE_HAL_OK, helike_hal_read_gps_vz(hal, &vz));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, -0.2f, vz);

    helike_hal_mock_config_t cfg = {
        .pressure_kpa = 80.0f,
        .accel_g = 2.0f,
        .vz_ms = -1.0f,
        .baro_err = HELIKE_HAL_OK,
        .imu_err = HELIKE_HAL_ERR_UNAVAILABLE,
        .gps_err = HELIKE_HAL_ERR_UNAVAILABLE,
    };
    helike_hal_mock_configure(&cfg);
    float pressure = 0.0f;
    float sentinel = 123.0f;
    TEST_ASSERT_EQUAL(HELIKE_HAL_OK, helike_hal_read_baro(hal, &pressure));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 80.0f, pressure);
    TEST_ASSERT_EQUAL(HELIKE_HAL_ERR_UNAVAILABLE,
                      helike_hal_read_imu(hal, &sentinel));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 123.0f, sentinel);
    TEST_ASSERT_EQUAL(HELIKE_HAL_ERR_UNAVAILABLE,
                      helike_hal_read_gps_vz(hal, &vz));
}

static void test_hal_argument_guards(void)
{
    TEST_ASSERT_EQUAL(HELIKE_HAL_ERR_INVALID_ARG, helike_hal_init(NULL));
    TEST_ASSERT_EQUAL(HELIKE_HAL_ERR_INVALID_ARG,
                      helike_hal_read_baro(NULL, NULL));
    TEST_ASSERT_EQUAL(HELIKE_HAL_ERR_INVALID_ARG,
                      helike_hal_read_imu(NULL, NULL));
    TEST_ASSERT_EQUAL(HELIKE_HAL_ERR_INVALID_ARG,
                      helike_hal_read_gps_vz(NULL, NULL));
    helike_hal_mock_configure(NULL);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_mock_requires_init);
    RUN_TEST(test_mock_defaults_and_injected_faults);
    RUN_TEST(test_hal_argument_guards);
    return UNITY_END();
}
