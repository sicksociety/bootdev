#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_set_and_get, {
    snek_object_t *arr = new_snek_array(2);
    snek_object_t *first = new_snek_string("First");
    snek_object_t *second = new_snek_integer(42);

    // Set elements
    assert_true(snek_array_set(arr, 0, first));
    assert_true(snek_array_set(arr, 1, second));

    // Get and verify first element
    snek_object_t *got_first = snek_array_get(arr, 0);
    assert_not_null(got_first, "Should get first element");
    assert_int(got_first->kind, ==, STRING, "First should be STRING");
    assert_ptr(first, ==, got_first, "Should be same object");

    // Get and verify second element
    snek_object_t *got_second = snek_array_get(arr, 1);
    assert_not_null(got_second, "Should get second element");
    assert_int(got_second->kind, ==, INTEGER, "Second should be INTEGER");
    assert_ptr(second, ==, got_second, "Should be same object");

    boot_free(first->data.v_string);
    boot_free(first);
    boot_free(second);
    boot_free(arr->data.v_array.elements);
    boot_free(arr);
    assert(boot_all_freed());
});

munit_case(RUN, test_set_out_of_bounds, {
    snek_object_t *arr = new_snek_array(2);
    snek_object_t *obj = new_snek_integer(1);

    // Valid index
    assert_true(snek_array_set(arr, 0, obj));
    assert_true(snek_array_set(arr, 1, obj));

    // Out of bounds
    assert_false(snek_array_set(arr, 2, obj));
    assert_false(snek_array_set(arr, 100, obj));

    boot_free(obj);
    boot_free(arr->data.v_array.elements);
    boot_free(arr);
    assert(boot_all_freed());
});

munit_case(RUN, test_get_out_of_bounds, {
    snek_object_t *arr = new_snek_array(2);
    snek_object_t *obj = new_snek_integer(1);
    snek_array_set(arr, 0, obj);

    // Valid index
    assert_not_null(snek_array_get(arr, 0), "Should get valid index");

    // Out of bounds
    assert_null(snek_array_get(arr, 2), "Should return NULL for out of bounds");
    assert_null(snek_array_get(arr, 100), "Should return NULL for out of bounds");

    boot_free(obj);
    boot_free(arr->data.v_array.elements);
    boot_free(arr);
    assert(boot_all_freed());
});

munit_case(RUN, test_null_checks, {
    snek_object_t *arr = new_snek_array(2);
    snek_object_t *obj = new_snek_integer(1);

    // NULL array
    assert_false(snek_array_set(NULL, 0, obj));
    assert_null(snek_array_get(NULL, 0), "Should return NULL for NULL array");

    // NULL value
    assert_false(snek_array_set(arr, 0, NULL));

    boot_free(obj);
    boot_free(arr->data.v_array.elements);
    boot_free(arr);
    assert(boot_all_freed());
});

munit_case(RUN, test_wrong_type, {
    snek_object_t *not_array = new_snek_integer(42);
    snek_object_t *obj = new_snek_integer(1);

    // Trying to use non-array as array
    assert_false(snek_array_set(not_array, 0, obj));
    assert_null(snek_array_get(not_array, 0), "Should return NULL for non-array");

    boot_free(not_array);
    boot_free(obj);
    assert(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/set_and_get", test_set_and_get),
        munit_test("/set_out_of_bounds", test_set_out_of_bounds),
        munit_test("/get_out_of_bounds", test_get_out_of_bounds),
        munit_test("/null_checks", test_null_checks),
        munit_test("/wrong_type", test_wrong_type),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("snek-array-access", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
