#include "../../include/munit.h"
#include "color.h"

munit_case(RUN, test_color_enum_defined, {
    assert_int(RED, ==, 0, "RED should be defined as 0");
    assert_int(GREEN, ==, 1, "GREEN should be defined as 1");
    assert_int(BLUE, ==, 2, "BLUE should be defined as 2");
});

munit_case(RUN, test_color_enum_values_correct, {
    assert_int(RED, !=, 4, "RED should not be 4");
    assert_int(GREEN, !=, 2, "GREEN should not be 2");
    assert_int(BLUE, !=, 0, "BLUE should not be 0");
});

munit_case(RUN, test_color_enum_sequential, {
    assert_int(GREEN - RED, ==, 1, "GREEN should be RED + 1");
    assert_int(BLUE - GREEN, ==, 1, "BLUE should be GREEN + 1");
});

int main() {
    MunitTest tests[] = {
        munit_test("/values_defined", test_color_enum_defined),
        munit_test("/values_correct", test_color_enum_values_correct),
        munit_test("/values_sequential", test_color_enum_sequential),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("enums", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
