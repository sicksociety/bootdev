#include <stdlib.h>
#include "../../include/munit.h"
#include "snekstack.h"
#include "exercise.h"

munit_case(RUN, multiple_types_stack, {
    my_stack_t* s = stack_new(4);
    munit_assert_not_null(s, "Must allocate a new stack");

    stack_push_multiple_types(s);
    assert_int(s->count, ==, 2, "Should have two items in the stack");

    float* f = s->data[0];
    munit_assert_float(*f, ==, 3.14f, "Float should be 3.14");

    char* string = s->data[1];
    assert_string_equal(string, "Sneklang is blazingly slow!", "String should match");

    free(f);
    free(string);
    stack_free(s);
})

int main() {
    MunitTest tests[] = {
        munit_test("/multiple_types_stack", multiple_types_stack),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("multiple_types", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
