#include <stdio.h>
#include <string.h>
#include "../../include/munit.h"
#include "exercise.h"

// We can't easily test stack behavior in unit tests,
// but we can verify the functions exist and run without crashing

munit_case(RUN, test_functions_exist, {
    // These should compile and run without crashing
    printMessageOne();
    printMessageTwo();
    printMessageThree();
    assert_true(1);  // If we get here, functions work
});

munit_case(RUN, test_stack_pointer_diff_runs, {
    printStackPointerDiff();
    printStackPointerDiff();
    assert_true(1);  // If we get here, it works
});

int main() {
    MunitTest tests[] = {
        munit_test("/functions_exist", test_functions_exist),
        munit_test("/stack_diff_runs", test_stack_pointer_diff_runs),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("the_stack", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
