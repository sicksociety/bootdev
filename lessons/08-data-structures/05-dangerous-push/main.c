#include <stdlib.h>
#include "../../include/munit.h"
#include "snekstack.h"
#include "exercise.h"

munit_case(RUN, heterogenous_stack, {
    my_stack_t* s = stack_new(2);
    munit_assert_not_null(s, "Must allocate a new stack");

    scary_double_push(s);
    assert_int(s->count, ==, 2, "Should have two items in the stack");

    int value = (int)(size_t)s->data[0];
    assert_int(value, ==, 1337, "First item should be raw int 1337");

    int* pointer = s->data[1];
    munit_assert_not_null(pointer, "Second item should be a valid pointer");
    assert_int(*pointer, ==, 1024, "Second item should point to 1024");

    free(pointer);
    stack_free(s);
})

int main() {
    MunitTest tests[] = {
        munit_test("/heterogenous_stack", heterogenous_stack),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("dangerous_push", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
