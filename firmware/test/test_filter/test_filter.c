#include <math.h>
#include <unity.h>

#include "helike_core.h"
#include "helike_ema.h"
#include "helike_vz_filter.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static bool _fake_init(void *ctx)
{
    if (ctx == NULL) {
        return false;
    }
    *(float *)ctx = 0.0f;
    return true;
}

static bool _fake_update(void *ctx, float sample, uint32_t dt_ms,
                         float *filtered_ms)
{
    if (ctx == NULL || filtered_ms == NULL || !isfinite(sample) ||
        dt_ms == 0U) {
        return false;
    }
    *(float *)ctx = sample;
    *filtered_ms = sample;
    return true;
}

static void _fake_reset(void *ctx)
{
    if (ctx != NULL) {
        *(float *)ctx = 0.0f;
    }
}

static const helike_vz_filter_ops_t _fake_ops = {
    .name = "fake",
    .init = _fake_init,
    .update = _fake_update,
    .reset = _fake_reset,
};

static void test_filter_ema_adapter(void)
{
    helike_ema_t ema;
    helike_vz_filter_t filter = helike_ema_filter(&ema);
    TEST_ASSERT_EQUAL_STRING("ema", helike_vz_filter_name(&filter));
    TEST_ASSERT_TRUE(helike_vz_filter_init(&filter));

    float out = 0.0f;
    TEST_ASSERT_TRUE(helike_vz_filter_update(&filter, 10.0f, 200U, &out));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 10.0f, out);
    TEST_ASSERT_TRUE(helike_vz_filter_update(&filter, 0.0f, 200U, &out));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 6.0f, out);
    TEST_ASSERT_FALSE(helike_vz_filter_update(&filter, 100.0f, 0U, &out));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 6.0f, out);
    TEST_ASSERT_FALSE(
        helike_vz_filter_update(&filter, NAN, 200U, &out));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 6.0f, out);

    helike_vz_filter_reset(&filter);
    TEST_ASSERT_TRUE(helike_vz_filter_update(&filter, 7.0f, 0U, &out));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 7.0f, out);
}

static void test_filter_invalid_handles(void)
{
    helike_vz_filter_t vazio = {0};
    float out = 0.0f;

    TEST_ASSERT_FALSE(helike_vz_filter_init(NULL));
    TEST_ASSERT_FALSE(helike_vz_filter_init(&vazio));
    TEST_ASSERT_FALSE(helike_vz_filter_update(&vazio, 1.0f, 200U, &out));
    TEST_ASSERT_FALSE(helike_vz_filter_update(NULL, 1.0f, 200U, &out));
    TEST_ASSERT_EQUAL_STRING("unknown", helike_vz_filter_name(&vazio));
    TEST_ASSERT_EQUAL_STRING("unknown", helike_vz_filter_name(NULL));
    helike_vz_filter_reset(&vazio);

    helike_ema_t ema;
    helike_vz_filter_t filter = helike_ema_filter(&ema);
    TEST_ASSERT_TRUE(helike_vz_filter_init(&filter));
    TEST_ASSERT_FALSE(helike_vz_filter_update(&filter, 1.0f, 200U, NULL));
}

static void test_filter_swap_in_core(void)
{
    helike_core_t core;
    helike_core_result_t result = {0};
    float fake_state = 0.0f;
    helike_vz_filter_t filter = {
        .ops = &_fake_ops,
        .ctx = &fake_state,
    };

    TEST_ASSERT_EQUAL_STRING("fake", helike_vz_filter_name(&filter));
    TEST_ASSERT_TRUE(helike_core_init(&core, filter));

    helike_raw_sample_t raw = {100.0f, 1.0f, -2.0f};
    TEST_ASSERT_TRUE(helike_core_process(&core, &raw, 200U, &result));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, -2.0f, result.state.vz_filtered_ms);
    TEST_ASSERT_TRUE(result.state.descent);

    raw = (helike_raw_sample_t){99.0f, 1.0f, 3.0f};
    TEST_ASSERT_TRUE(helike_core_process(&core, &raw, 200U, &result));
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 3.0f, result.state.vz_filtered_ms);
    TEST_ASSERT_TRUE(result.state.descent);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_filter_ema_adapter);
    RUN_TEST(test_filter_invalid_handles);
    RUN_TEST(test_filter_swap_in_core);
    return UNITY_END();
}
