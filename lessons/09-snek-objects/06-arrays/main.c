#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_create_array, {
    snek_object_t *obj = new_snek_array(3);

    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, ARRAY, "kind should be ARRAY");
    assert_int(obj->data.v_array.size, ==, 3, "size should be 3");
    assert_not_null(obj->data.v_array.elements, "elements should be allocated");

    boot_free(obj->data.v_array.elements);
    boot_free(obj);
    assert(boot_all_freed());
});

munit_case(RUN, test_elements_initialized_null, {
    snek_object_t *obj = new_snek_array(3);

    // calloc should initialize all elements to NULL
    assert_ptr_null(obj->data.v_array.elements[0], "Element 0 should be NULL");
    assert_ptr_null(obj->data.v_array.elements[1], "Element 1 should be NULL");
    assert_ptr_null(obj->data.v_array.elements[2], "Element 2 should be NULL");

    boot_free(obj->data.v_array.elements);
    boot_free(obj);
    assert(boot_all_freed());
});

munit_case(RUN, test_empty_array, {
    snek_object_t *obj = new_snek_array(0);

    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, ARRAY, "kind should be ARRAY");
    assert_int(obj->data.v_array.size, ==, 0, "size should be 0");

    boot_free(obj->data.v_array.elements);
    boot_free(obj);
    assert(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/create", test_create_array),
        munit_test("/null_elements", test_elements_initialized_null),
        munit_test("/empty", test_empty_array),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("snek-array", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
