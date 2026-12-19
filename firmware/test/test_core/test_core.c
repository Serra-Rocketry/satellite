#include <math.h>
#include <unity.h>

#include "helike_core.h"
#include "helike_ema.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_core_discards_invalid_and_retains_last_valid(void)
{
    helike_core_t core;
    helike_ema_t ema;
    TEST_ASSERT_TRUE(helike_core_init(&core, helike_ema_filter(&ema)));
    helike_core_result_t result = {0};

    helike_raw_sample_t invalid = {NAN, 1.0f, -0.2f};
    TEST_ASSERT_FALSE(helike_core_process(&core, &invalid, 200U, &result));
    TEST_ASSERT_FALSE(result.accepted);
    TEST_ASSERT_FALSE(result.state.has_valid);
    TEST_ASSERT_EQUAL_UINT32(1U, core.invalid_samples);

    helike_raw_sample_t valid = {101.325f, 1.0f, -0.2f};
    TEST_ASSERT_TRUE(helike_core_process(&core, &valid, 200U, &result));
    TEST_ASSERT_TRUE(result.accepted);
    TEST_ASSERT_TRUE(result.state.has_valid);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, result.state.altitude_m);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, -0.2f, result.state.vz_filtered_ms);
    TEST_ASSERT_FALSE(result.state.descent);

    invalid = (helike_raw_sample_t){10.0f, 1.0f, -0.2f};
    TEST_ASSERT_FALSE(helike_core_process(&core, &invalid, 200U, &result));
    TEST_ASSERT_FALSE(result.accepted);
    TEST_ASSERT_TRUE(result.state.has_valid);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 101.325f, result.state.pressure_kpa);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, result.state.altitude_m);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, -0.2f, result.state.vz_filtered_ms);
    TEST_ASSERT_EQUAL_UINT32(2U, core.invalid_samples);
    TEST_ASSERT_EQUAL_UINT32(1U, core.valid_samples);
}

static void test_core_descent_latch_and_dt_zero(void)
{
    helike_core_t core;
    helike_ema_t ema;
    TEST_ASSERT_TRUE(helike_core_init(&core, helike_ema_filter(&ema)));
    helike_core_result_t result = {0};

    helike_raw_sample_t sample = {100.0f, 1.0f, -0.2f};
    TEST_ASSERT_TRUE(helike_core_process(&core, &sample, 200U, &result));
    TEST_ASSERT_TRUE(result.state.altitude_m > 100.0f);

    sample = (helike_raw_sample_t){99.0f, 1.0f, -0.8f};
    TEST_ASSERT_TRUE(helike_core_process(&core, &sample, 200U, &result));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, -0.44f, result.state.vz_filtered_ms);
    TEST_ASSERT_FALSE(result.state.descent);

    sample = (helike_raw_sample_t){98.0f, 1.0f, -2.0f};
    TEST_ASSERT_TRUE(helike_core_process(&core, &sample, 200U, &result));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, -1.064f, result.state.vz_filtered_ms);
    TEST_ASSERT_TRUE(result.state.descent);

    sample = (helike_raw_sample_t){98.0f, 1.0f, 5.0f};
    TEST_ASSERT_TRUE(helike_core_process(&core, &sample, 0U, &result));
    TEST_ASSERT_TRUE(result.accepted);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, -1.064f, result.state.vz_filtered_ms);
    TEST_ASSERT_TRUE(result.state.descent);

    sample = (helike_raw_sample_t){97.0f, 1.0f, NAN};
    TEST_ASSERT_FALSE(helike_core_process(&core, &sample, 200U, &result));
    TEST_ASSERT_TRUE(result.state.descent);
    TEST_ASSERT_TRUE(result.state.has_valid);
}

static void test_core_guards(void)
{
    helike_core_result_t result = {0};
    TEST_ASSERT_FALSE(helike_core_process(NULL, NULL, 200U, &result));
    TEST_ASSERT_FALSE(helike_core_init(NULL, (helike_vz_filter_t){0}));

    helike_core_t core;
    helike_ema_t ema;
    TEST_ASSERT_FALSE(helike_core_init(&core, (helike_vz_filter_t){0}));
    TEST_ASSERT_FALSE(helike_core_process(&core, NULL, 200U, NULL));
    TEST_ASSERT_FALSE(helike_core_init(&core, (helike_vz_filter_t){0}));
    TEST_ASSERT_TRUE(helike_core_init(&core, helike_ema_filter(&ema)));
    TEST_ASSERT_FALSE(helike_core_process(&core, NULL, 200U, NULL));
    TEST_ASSERT_EQUAL_UINT32(1U, core.invalid_samples);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_core_discards_invalid_and_retains_last_valid);
    RUN_TEST(test_core_descent_latch_and_dt_zero);
    RUN_TEST(test_core_guards);
    return UNITY_END();
}
