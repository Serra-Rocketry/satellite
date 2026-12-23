#include <math.h>
#include <unity.h>

#include "helike_descent.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_descent_latch_vector(void)
{
    helike_descent_t descent;
    helike_descent_init(&descent);

    TEST_ASSERT_FALSE(helike_descent_update(&descent, 100.0f, 5.0f));
    TEST_ASSERT_TRUE(helike_descent_update(&descent, 120.0f, -0.6f));
    TEST_ASSERT_TRUE(helike_descent_update(&descent, 110.0f, -1.0f));
    TEST_ASSERT_TRUE(helike_descent_update(&descent, 100.0f, 2.0f));
    TEST_ASSERT_TRUE(helike_descent_update(&descent, 100.0f, NAN));
    TEST_ASSERT_TRUE(helike_descent_latched(&descent));
}

static void test_descent_threshold_and_invalid(void)
{
    helike_descent_t descent;
    helike_descent_init(&descent);

    TEST_ASSERT_FALSE(helike_descent_update(&descent, 100.0f, -0.5f));
    TEST_ASSERT_FALSE(helike_descent_update(&descent, 100.0f, -0.49f));
    TEST_ASSERT_FALSE(helike_descent_update(&descent, NAN, -1.0f));
    TEST_ASSERT_FALSE(helike_descent_update(&descent, 100.0f, NAN));
    TEST_ASSERT_FALSE(helike_descent_update(&descent, 100.0f, INFINITY));
    TEST_ASSERT_FALSE(helike_descent_latched(&descent));

    TEST_ASSERT_TRUE(helike_descent_update(&descent, 100.0f, -0.51f));
    TEST_ASSERT_TRUE(helike_descent_update(&descent, 100.0f, INFINITY));
    TEST_ASSERT_TRUE(helike_descent_latched(&descent));

    TEST_ASSERT_FALSE(helike_descent_update(NULL, 100.0f, -1.0f));
    TEST_ASSERT_FALSE(helike_descent_latched(NULL));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_descent_latch_vector);
    RUN_TEST(test_descent_threshold_and_invalid);
    return UNITY_END();
}
