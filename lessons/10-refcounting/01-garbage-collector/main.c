#include "munit.h"

// This lesson introduces garbage collection concepts.
// No implementation needed - just understand the concepts!

// Quiz: Which of these languages uses garbage collection?
// A) C
// B) Go
// C) Rust
// D) Assembly

// Answer: B) Go
// Go uses a concurrent garbage collector to automatically manage memory.
// C and Assembly require manual memory management.
// Rust uses ownership and borrowing instead of GC.

munit_case(RUN, test_gc_concept, {
    // This test just verifies you've read the lesson
    // Go uses garbage collection
    int go_has_gc = 1;
    assert_int(go_has_gc, ==, 1, "Go uses garbage collection");
});

munit_case(RUN, test_c_no_gc, {
    // C does NOT have garbage collection
    int c_has_gc = 0;
    assert_int(c_has_gc, ==, 0, "C does not have garbage collection");
});

int main() {
    MunitTest tests[] = {
        munit_test("/gc_concept", test_gc_concept),
        munit_test("/c_no_gc", test_c_no_gc),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("garbage-collector", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
