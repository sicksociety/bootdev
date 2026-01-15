#include <string.h>
#include "../../include/munit.h"
#include "exercise.h"

munit_case(RUN, test_pool_size, {
    char buffer[10];
    int size = create_pool(buffer, 10);
    assert_int(size, ==, 1024 * 10, "Pool should be 10 KB");
});

munit_case(RUN, test_pool_initial_string, {
    char buffer[10];
    create_pool(buffer, 10);
    assert_string_equal(buffer, "snek", "Initial string should be 'snek'");
});

munit_case(RUN, test_safe_stack_size, {
    int safe_size = get_safe_stack_size();
    // Should be reasonable: more than 1KB, less than 1MB
    assert_true(safe_size >= 1024);
    assert_true(safe_size <= 1024 * 1024);
});

int main() {
    MunitTest tests[] = {
        munit_test("/pool_size", test_pool_size),
        munit_test("/initial_string", test_pool_initial_string),
        munit_test("/safe_size", test_safe_stack_size),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("stack_overflow", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
