#include <stdio.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_inc_refcount, {
    snek_object_t *obj = new_snek_integer(10);
    assert_int(obj->refcount, ==, 1, "Refcount should be 1 on creation");

    refcount_inc(obj);
    assert_int(obj->refcount, ==, 2, "Refcount should be incremented");

    boot_free(obj);
});

munit_case(RUN, test_inc_refcount_multiple, {
    snek_object_t *obj = new_snek_float(4.20);
    assert_int(obj->refcount, ==, 1, "Refcount should be 1 on creation");

    refcount_inc(obj);
    refcount_inc(obj);
    refcount_inc(obj);
    refcount_inc(obj);
    refcount_inc(obj);
    assert_int(obj->refcount, ==, 6, "Refcount should be incremented to 6");

    boot_free(obj);
});

munit_case(RUN, test_null_obj, {
    // Should not crash when passed NULL
    refcount_inc(NULL);
    assert(1);  // If we get here, NULL was handled safely
});

int main() {
    MunitTest tests[] = {
        munit_test("/inc_refcount", test_inc_refcount),
        munit_test("/inc_refcount_multiple", test_inc_refcount_multiple),
        munit_test("/null_obj", test_null_obj),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("increment", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
