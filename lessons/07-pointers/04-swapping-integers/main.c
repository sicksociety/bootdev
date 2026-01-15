#include "../../include/munit.h"
#include "exercise.h"

munit_case(RUN, test_swap, {
    int a = 5, b = 10;
    swap_ints(&a, &b);
    assert_int(a, ==, 10, "a should be 10");
    assert_int(b, ==, 5, "b should be 5");
});

int main() {
    MunitTest tests[] = {
        munit_test("/swap", test_swap),
        munit_null_test,
    };
    MunitSuite suite = munit_suite("swap_ints", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
