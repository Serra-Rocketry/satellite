#include <math.h>
#include <unity.h>

#include "helike_ema.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_ema_helike_i_vector(void)
{
    helike_ema_t ema;
    helike_ema_init(&ema);

    TEST_ASSERT_TRUE(helike_ema_update(&ema, 10.0f, 200U));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 10.0f, ema.value);

    TEST_ASSERT_TRUE(helike_ema_update(&ema, 0.0f, 200U));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 6.0f, ema.value);

    TEST_ASSERT_TRUE(helike_ema_update(&ema, -5.0f, 200U));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 1.6f, ema.value);
}

static void test_ema_dt_zero_and_invalid_samples(void)
{
    helike_ema_t ema;
    helike_ema_init(&ema);
    TEST_ASSERT_TRUE(helike_ema_update(&ema, 7.0f, 0U));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 7.0f, ema.value);

    TEST_ASSERT_FALSE(helike_ema_update(&ema, 100.0f, 0U));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 7.0f, ema.value);

    TEST_ASSERT_FALSE(helike_ema_update(&ema, NAN, 200U));
    TEST_ASSERT_FALSE(helike_ema_update(&ema, INFINITY, 200U));
    TEST_ASSERT_FALSE(helike_ema_update(&ema, 200.0f, 200U));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 7.0f, ema.value);

    TEST_ASSERT_FALSE(helike_ema_update(NULL, 1.0f, 200U));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_ema_helike_i_vector);
    RUN_TEST(test_ema_dt_zero_and_invalid_samples);
    return UNITY_END();
}
