#include <stdlib.h>

#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_positive, {
    snek_object_t *obj = new_snek_integer(42);
    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, INTEGER, "kind should be INTEGER");
    assert_int(obj->data.v_int, ==, 42, "Should store positive numbers");

    free(obj);
});

munit_case(RUN, test_zero, {
    snek_object_t *obj = new_snek_integer(0);
    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, INTEGER, "kind should be INTEGER");
    assert_int(obj->data.v_int, ==, 0, "Should store zero");

    free(obj);
});

munit_case(RUN, test_negative, {
    snek_object_t *obj = new_snek_integer(-5);
    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, INTEGER, "kind should be INTEGER");
    assert_int(obj->data.v_int, ==, -5, "Should store negative numbers");

    free(obj);
});

int main() {
    MunitTest tests[] = {
        munit_test("/positive", test_positive),
        munit_test("/zero", test_zero),
        munit_test("/negative", test_negative),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("snek-integer", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
