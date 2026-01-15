#include <string.h>
#include "../../include/munit.h"
#include "exercise.h"

munit_case(RUN, test_stack_sum_5, {
    int result = stack_sum(5);
    assert_int(result, ==, 10, "sum of 0+1+2+3+4 should be 10");
});

munit_case(RUN, test_stack_sum_10, {
    int result = stack_sum(10);
    assert_int(result, ==, 45, "sum of 0-9 should be 45");
});

munit_case(RUN, test_stack_sum_1, {
    int result = stack_sum(1);
    assert_int(result, ==, 0, "sum of just 0 should be 0");
});

munit_case(RUN, test_stack_vs_heap_answer, {
    const char* answer = get_stack_vs_heap_answer();
    assert_string_equal(answer, "stack", "Stack is more performant for local variables");
});

int main() {
    MunitTest tests[] = {
        munit_test("/sum_5", test_stack_sum_5),
        munit_test("/sum_10", test_stack_sum_10),
        munit_test("/sum_1", test_stack_sum_1),
        munit_test("/stack_vs_heap", test_stack_vs_heap_answer),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("why_stack", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
