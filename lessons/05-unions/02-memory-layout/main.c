#include <limits.h>
#include "../../include/munit.h"
#include "layout.h"

munit_case(RUN, test_negative_as_unsigned, {
    // -1 in two's complement is all 1s, which is UINT_MAX as unsigned
    unsigned int result = get_value_as_err(-1);
    assert_uint(result, ==, UINT_MAX, "-1 should be UINT_MAX as unsigned");
});

munit_case(RUN, test_uint_max_as_signed, {
    // UINT_MAX (all 1s) is -1 when interpreted as signed
    int result = get_err_as_value(UINT_MAX);
    assert_int(result, ==, -1, "UINT_MAX should be -1 as signed");
});

munit_case(RUN, test_negative_420, {
    // -420 as unsigned should be a large positive number
    unsigned int result = get_value_as_err(-420);
    assert_true(result > 0);
    assert_true(result > 4000000000U);  // Should be close to UINT_MAX
});

munit_case(RUN, test_zero_same_both_ways, {
    // Zero is zero in both signed and unsigned
    assert_uint(get_value_as_err(0), ==, 0, "0 should be 0");
    assert_int(get_err_as_value(0), ==, 0, "0 should be 0");
});

int main() {
    MunitTest tests[] = {
        munit_test("/negative_as_unsigned", test_negative_as_unsigned),
        munit_test("/uint_max_as_signed", test_uint_max_as_signed),
        munit_test("/negative_420", test_negative_420),
        munit_test("/zero_both_ways", test_zero_same_both_ways),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("memory_layout", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
