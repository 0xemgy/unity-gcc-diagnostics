#include "unity.h"
#include "calc.h"

void setUp(void) {}
void tearDown(void) {}

static void test_add_positive(void)
{
    TEST_ASSERT_EQUAL_INT(5, calc_add(2, 3));
}

static void test_add_negative(void)
{
    TEST_ASSERT_EQUAL_INT(-1, calc_add(2, -3));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_add_positive);
    RUN_TEST(test_add_negative);
    return UNITY_END();
}
