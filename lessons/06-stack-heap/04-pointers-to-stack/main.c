#include "../../include/munit.h"
#include "exercise.h"

munit_case(RUN, test_new_coord_basic, {
    coord_t c = new_coord(10, 20);
    assert_int(c.x, ==, 10, "x should be 10");
    assert_int(c.y, ==, 20, "y should be 20");
});

munit_case(RUN, test_new_coord_multiple, {
    coord_t c1 = new_coord(10, 20);
    coord_t c2 = new_coord(30, 40);
    coord_t c3 = new_coord(50, 60);
    
    // Each should have independent values
    assert_int(c1.x, ==, 10, "c1.x should be 10");
    assert_int(c1.y, ==, 20, "c1.y should be 20");
    assert_int(c2.x, ==, 30, "c2.x should be 30");
    assert_int(c2.y, ==, 40, "c2.y should be 40");
    assert_int(c3.x, ==, 50, "c3.x should be 50");
    assert_int(c3.y, ==, 60, "c3.y should be 60");
});

munit_case(RUN, test_new_coord_negative, {
    coord_t c = new_coord(-5, -10);
    assert_int(c.x, ==, -5, "x should be -5");
    assert_int(c.y, ==, -10, "y should be -10");
});

int main() {
    MunitTest tests[] = {
        munit_test("/basic", test_new_coord_basic),
        munit_test("/multiple", test_new_coord_multiple),
        munit_test("/negative", test_new_coord_negative),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("pointers_to_stack", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
