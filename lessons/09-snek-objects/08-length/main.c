#include <string.h>

#include "bootlib.h"
#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_null, {
    assert_int(snek_length(NULL), ==, -1, "NULL should return -1");
});

munit_case(RUN, test_integer, {
    snek_object_t *obj = new_snek_integer(42);
    assert_int(snek_length(obj), ==, 1, "Integers have length 1");

    boot_free(obj);
    assert(boot_all_freed());
});

munit_case(RUN, test_float, {
    snek_object_t *obj = new_snek_float(3.14f);
    assert_int(snek_length(obj), ==, 1, "Floats have length 1");

    boot_free(obj);
    assert(boot_all_freed());
});

munit_case(RUN, test_string, {
    snek_object_t *short_str = new_snek_string("hello");
    assert_int(snek_length(short_str), ==, 5, "String length should be 5");

    snek_object_t *long_str = new_snek_string("hello, world!");
    assert_int(snek_length(long_str), ==, (int)strlen("hello, world!"), "Should use strlen");

    snek_object_t *empty_str = new_snek_string("");
    assert_int(snek_length(empty_str), ==, 0, "Empty string has length 0");

    boot_free(short_str->data.v_string);
    boot_free(short_str);
    boot_free(long_str->data.v_string);
    boot_free(long_str);
    boot_free(empty_str->data.v_string);
    boot_free(empty_str);
    assert(boot_all_freed());
});

munit_case(RUN, test_vector3, {
    snek_object_t *i = new_snek_integer(1);
    snek_object_t *vec = new_snek_vector3(i, i, i);
    assert_int(snek_length(vec), ==, 3, "Vector3 always has length 3");

    boot_free(i);
    boot_free(vec);
    assert(boot_all_freed());
});

munit_case(RUN, test_array, {
    snek_object_t *arr = new_snek_array(5);
    assert_int(snek_length(arr), ==, 5, "Array length should be its size");

    snek_object_t *empty_arr = new_snek_array(0);
    assert_int(snek_length(empty_arr), ==, 0, "Empty array has length 0");

    boot_free(arr->data.v_array.elements);
    boot_free(arr);
    boot_free(empty_arr->data.v_array.elements);
    boot_free(empty_arr);
    assert(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/null", test_null),
        munit_test("/integer", test_integer),
        munit_test("/float", test_float),
        munit_test("/string", test_string),
        munit_test("/vector3", test_vector3),
        munit_test("/array", test_array),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("snek-length", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
