#include <stdio.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_int_has_refcount, {
    snek_object_t *obj = new_snek_integer(10);
    assert_int(obj->refcount, ==, 1, "Refcount should be 1 on creation");
    boot_free(obj);
});

munit_case(RUN, test_float_has_refcount, {
    snek_object_t *obj = new_snek_float(42.0);
    assert_int(obj->refcount, ==, 1, "Refcount should be 1 on creation");
    boot_free(obj);
});

munit_case(RUN, test_string_has_refcount, {
    snek_object_t *obj = new_snek_string("hello");
    assert_int(obj->refcount, ==, 1, "Refcount should be 1 on creation");
    boot_free(obj->data.v_string);
    boot_free(obj);
});

int main() {
    MunitTest tests[] = {
        munit_test("/int_refcount", test_int_has_refcount),
        munit_test("/float_refcount", test_float_has_refcount),
        munit_test("/string_refcount", test_string_has_refcount),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("refcounting", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
