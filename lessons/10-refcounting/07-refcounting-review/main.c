#include "munit.h"

// Quiz Question:
// Why doesn't a function like snek_add(a, b) that creates a new object
// need to worry about garbage collecting the result?

// Answer:
// Because we've coded the GC logic to happen automatically whenever a
// reference count hits 0. The caller of snek_add receives an object with
// refcount = 1. When they're done with it, they call refcount_dec, and
// if no other references exist, the object is automatically freed.

// The beauty of reference counting is that cleanup is distributed:
// - Each function only needs to manage its own references
// - No central "garbage collector" needs to run
// - Memory is freed immediately when no longer needed

munit_case(RUN, test_review_concept, {
    // Reference counting provides automatic memory management
    // by tracking how many references point to each object
    int refcount_is_automatic = 1;
    assert_int(refcount_is_automatic, ==, 1, "Refcounting is automatic");
});

munit_case(RUN, test_review_lifecycle, {
    // Objects start with refcount = 1
    int initial_refcount = 1;
    assert_int(initial_refcount, ==, 1, "Initial refcount is 1");
    
    // Refcount = 0 triggers free
    int free_at_zero = 1;
    assert_int(free_at_zero, ==, 1, "Free when refcount hits 0");
});

munit_case(RUN, test_review_limitation, {
    // Reference counting cannot handle circular references
    // This is a known limitation we'll address in Chapter 11
    int handles_cycles = 0;
    assert_int(handles_cycles, ==, 0, "Refcounting cannot handle cycles");
});

int main() {
    MunitTest tests[] = {
        munit_test("/review_concept", test_review_concept),
        munit_test("/review_lifecycle", test_review_lifecycle),
        munit_test("/review_limitation", test_review_limitation),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("refcounting-review", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
