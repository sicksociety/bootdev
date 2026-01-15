#include <stdlib.h>
#include "../../include/munit.h"
#include "exercise.h"

munit_case(RUN, test_allocate_scalar_list, {
    int* lst = allocate_scalar_list(5, 3);
    munit_assert_not_null(lst, "Should allocate successfully");
    assert_int(lst[0], ==, 0, "lst[0] should be 0");
    assert_int(lst[1], ==, 3, "lst[1] should be 3");
    assert_int(lst[2], ==, 6, "lst[2] should be 6");
    free(lst);
});

munit_case(RUN, test_allocate_and_free_many, {
    // This would fail without proper freeing!
    int count = allocate_and_free_lists(500, 50000);
    assert_int(count, ==, 500, "Should successfully allocate and free 500 lists");
});

munit_case(RUN, test_allocate_and_free_small, {
    int count = allocate_and_free_lists(10, 100);
    assert_int(count, ==, 10, "Should successfully allocate and free 10 lists");
});

int main() {
    MunitTest tests[] = {
        munit_test("/scalar_list", test_allocate_scalar_list),
        munit_test("/many_lists", test_allocate_and_free_many),
        munit_test("/small_lists", test_allocate_and_free_small),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("free", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
