#include <math.h>
#include <unity.h>

#include "helike_atmos.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_sea_level_altitude(void)
{
    float altitude = -1.0f;
    TEST_ASSERT_TRUE(helike_pressure_to_altitude_m(101.325f, &altitude));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, altitude);
}

static void test_known_pressure_altitude(void)
{
    float altitude = 0.0f;
    TEST_ASSERT_TRUE(helike_pressure_to_altitude_m(100.0f, &altitude));
    TEST_ASSERT_TRUE(altitude > 100.0f && altitude < 130.0f);

    TEST_ASSERT_TRUE(helike_pressure_to_altitude_m(80.0f, &altitude));
    TEST_ASSERT_TRUE(altitude > 1900.0f && altitude < 2100.0f);
}

static void test_invalid_altitude_inputs(void)
{
    float altitude = 0.0f;
    TEST_ASSERT_FALSE(helike_pressure_to_altitude_m(101.325f, NULL));
    TEST_ASSERT_FALSE(helike_pressure_to_altitude_m(29.0f, &altitude));
    TEST_ASSERT_FALSE(helike_pressure_to_altitude_m(121.0f, &altitude));
    TEST_ASSERT_FALSE(helike_pressure_to_altitude_m(NAN, &altitude));
    TEST_ASSERT_FALSE(helike_pressure_to_altitude_m(INFINITY, &altitude));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_sea_level_altitude);
    RUN_TEST(test_known_pressure_altitude);
    RUN_TEST(test_invalid_altitude_inputs);
    return UNITY_END();
}
