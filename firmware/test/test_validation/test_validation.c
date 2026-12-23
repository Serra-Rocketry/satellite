#include <math.h>
#include <unity.h>

#include "helike_validation.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_pressure_range(void)
{
    TEST_ASSERT_TRUE(helike_validate_pressure(30.0f));
    TEST_ASSERT_TRUE(helike_validate_pressure(101.325f));
    TEST_ASSERT_TRUE(helike_validate_pressure(120.0f));
    TEST_ASSERT_FALSE(helike_validate_pressure(29.999f));
    TEST_ASSERT_FALSE(helike_validate_pressure(120.001f));
    TEST_ASSERT_FALSE(helike_validate_pressure(NAN));
    TEST_ASSERT_FALSE(helike_validate_pressure(INFINITY));
    TEST_ASSERT_FALSE(helike_validate_pressure(-INFINITY));
}

static void test_accel_range(void)
{
    TEST_ASSERT_TRUE(helike_validate_accel(0.0f));
    TEST_ASSERT_TRUE(helike_validate_accel(19.999f));
    TEST_ASSERT_TRUE(helike_validate_accel(-19.999f));
    TEST_ASSERT_FALSE(helike_validate_accel(20.0f));
    TEST_ASSERT_FALSE(helike_validate_accel(-20.0f));
    TEST_ASSERT_FALSE(helike_validate_accel(NAN));
    TEST_ASSERT_FALSE(helike_validate_accel(INFINITY));
}

static void test_vz_range(void)
{
    TEST_ASSERT_TRUE(helike_validate_vz(0.0f));
    TEST_ASSERT_TRUE(helike_validate_vz(199.999f));
    TEST_ASSERT_TRUE(helike_validate_vz(-199.999f));
    TEST_ASSERT_FALSE(helike_validate_vz(200.0f));
    TEST_ASSERT_FALSE(helike_validate_vz(-200.0f));
    TEST_ASSERT_FALSE(helike_validate_vz(NAN));
    TEST_ASSERT_FALSE(helike_validate_vz(-INFINITY));
}

static void test_sample_validation(void)
{
    helike_raw_sample_t ok = {101.325f, 1.0f, -1.0f};
    TEST_ASSERT_TRUE(helike_validate_sample(&ok));

    helike_raw_sample_t bad = {10.0f, 1.0f, -1.0f};
    TEST_ASSERT_FALSE(helike_validate_sample(&bad));
    bad = (helike_raw_sample_t){101.325f, 25.0f, -1.0f};
    TEST_ASSERT_FALSE(helike_validate_sample(&bad));
    bad = (helike_raw_sample_t){101.325f, 1.0f, 250.0f};
    TEST_ASSERT_FALSE(helike_validate_sample(&bad));
    TEST_ASSERT_FALSE(helike_validate_sample(NULL));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_pressure_range);
    RUN_TEST(test_accel_range);
    RUN_TEST(test_vz_range);
    RUN_TEST(test_sample_validation);
    return UNITY_END();
}
