#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "../../include/munit.h"
#include "exercise.h"

// Helper function to check if a pointer is likely on the stack
static bool is_on_stack(void* ptr) {
    void* stack_top = __builtin_frame_address(0);
    uintptr_t stack_top_addr = (uintptr_t)stack_top;
    uintptr_t ptr_addr = (uintptr_t)ptr;
    uintptr_t threshold = 1024;
    return ptr_addr >= (stack_top_addr - threshold) && 
           ptr_addr <= (stack_top_addr + threshold);
}

munit_case(RUN, test_basic_greeting, {
    char* result = get_full_greeting("Hello", "Alice", 20);
    munit_assert_not_null(result, "Should return non-null");
    assert_string_equal(result, "Hello Alice", "Basic greeting should be correct");
    munit_assert_false(is_on_stack(result));
    free(result);
});

munit_case(RUN, test_short_buffer, {
    char* result = get_full_greeting("Hey", "Bob", 4);
    munit_assert_not_null(result, "Should return non-null");
    // snprintf truncates to fit buffer
    assert_string_equal(result, "Hey", "Should truncate to fit buffer");
    munit_assert_false(is_on_stack(result));
    free(result);
});

munit_case(RUN, test_different_names, {
    char* result = get_full_greeting("Hi", "World", 15);
    munit_assert_not_null(result, "Should return non-null");
    assert_string_equal(result, "Hi World", "Should combine greeting and name");
    free(result);
});

int main() {
    MunitTest tests[] = {
        munit_test("/basic_greeting", test_basic_greeting),
        munit_test("/short_buffer", test_short_buffer),
        munit_test("/different_names", test_different_names),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("the_heap", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
