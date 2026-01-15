#include <stdio.h>
#include <stdlib.h>

#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_cycle_problem, {
    // Create two arrays that will reference each other
    snek_object_t *first = new_snek_array(1);
    snek_object_t *second = new_snek_array(1);
    // refcounts: first = 1, second = 1

    // Create a cycle: first -> second -> first
    snek_array_set(first, 0, second);
    // refcounts: first = 1, second = 2

    snek_array_set(second, 0, first);
    // refcounts: first = 2, second = 2

    // Now release our references
    refcount_dec(first);
    refcount_dec(second);

    // Both objects still have refcount = 1 because they reference each other!
    // This is a memory leak - neither will ever be freed
    assert_int(first->refcount, ==, 1, "first refcount should be 1 (cycle keeps it alive)");
    assert_int(second->refcount, ==, 1, "second refcount should be 1 (cycle keeps it alive)");
});

int main() {
    MunitTest tests[] = {
        munit_test("/cycle_problem", test_cycle_problem),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("handling-cycles", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
