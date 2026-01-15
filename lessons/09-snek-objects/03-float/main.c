#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_positive, {
    snek_object_t *obj = new_snek_float(42.5f);
    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, FLOAT, "kind should be FLOAT");
    assert_float(obj->data.v_float, ==, 42.5f, "Should store positive floats");

    boot_free(obj);
    assert(boot_all_freed());
});

munit_case(RUN, test_zero, {
    snek_object_t *obj = new_snek_float(0.0f);
    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, FLOAT, "kind should be FLOAT");
    assert_float(obj->data.v_float, ==, 0.0f, "Should store zero");

    boot_free(obj);
    assert(boot_all_freed());
});

munit_case(RUN, test_negative, {
    snek_object_t *obj = new_snek_float(-3.14f);
    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, FLOAT, "kind should be FLOAT");
    assert_float(obj->data.v_float, ==, -3.14f, "Should store negative floats");

    boot_free(obj);
    assert(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/positive", test_positive),
        munit_test("/zero", test_zero),
        munit_test("/negative", test_negative),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("snek-float", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
