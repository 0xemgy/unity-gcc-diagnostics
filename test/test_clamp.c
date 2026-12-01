#include "unity.h"
#include "calc.h"

void setUp(void) {}
void tearDown(void) {}

static void test_clamp_inside_range(void)
{
    TEST_ASSERT_EQUAL_INT(5, calc_clamp(5, 0, 10));
}

static void test_clamp_below_range(void)
{
    TEST_ASSERT_EQUAL_INT(0, calc_clamp(-3, 0, 10));
}

static void test_clamp_above_range(void)
{
    TEST_ASSERT_EQUAL_INT(10, calc_clamp(42, 0, 10));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_clamp_inside_range);
    RUN_TEST(test_clamp_below_range);
    RUN_TEST(test_clamp_above_range);
    return UNITY_END();
}
