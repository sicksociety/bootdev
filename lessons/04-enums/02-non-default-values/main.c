#include "../../include/munit.h"
#include "color.h"

munit_case(RUN, test_colors_defined, {
    assert_int(RED, ==, 55, "RED should be 55 (nvim green!)");
    assert_int(GREEN, ==, 176, "GREEN should be 176 (nvim green!)");
    assert_int(BLUE, ==, 38, "BLUE should be 38 (nvim green!)");
});

munit_case(RUN, test_colors_not_default, {
    assert_int(RED, !=, 0, "RED should not be 0");
    assert_int(GREEN, !=, 1, "GREEN should not be 1");
    assert_int(BLUE, !=, 2, "BLUE should not be 2");
});

munit_case(RUN, test_color_typedef, {
    // This test verifies the typedef works
    color_t my_color = RED;
    assert_int(my_color, ==, 55, "color_t typedef should work");
});

int main() {
    MunitTest tests[] = {
        munit_test("/values_defined", test_colors_defined),
        munit_test("/not_default", test_colors_not_default),
        munit_test("/typedef_works", test_color_typedef),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("non_default_enums", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
