#include <stdlib.h>

#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_integer_constant, {
    assert_int(INTEGER, ==, 0, "INTEGER should be defined as 0");
});

munit_case(RUN, test_integer_obj, {
    snek_object_t *obj = malloc(sizeof(snek_object_t));
    obj->kind = INTEGER;
    obj->data.v_int = 42;

    assert_int(obj->kind, ==, INTEGER, "kind should be INTEGER");
    assert_int(obj->data.v_int, ==, 42, "v_int should be 42");

    free(obj);
});

munit_case(RUN, test_zero_value, {
    snek_object_t *obj = malloc(sizeof(snek_object_t));
    obj->kind = INTEGER;
    obj->data.v_int = 0;

    assert_int(obj->kind, ==, INTEGER, "kind should be INTEGER");
    assert_int(obj->data.v_int, ==, 0, "v_int should be 0");

    free(obj);
});

int main() {
    MunitTest tests[] = {
        munit_test("/integer_constant", test_integer_constant),
        munit_test("/integer_obj", test_integer_obj),
        munit_test("/zero_value", test_zero_value),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("snek-objects", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
