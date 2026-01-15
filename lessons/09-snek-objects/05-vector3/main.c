#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_returns_null, {
    snek_object_t *vec = new_snek_vector3(NULL, NULL, NULL);
    assert_null(vec, "Should return NULL when inputs are NULL");

    assert(boot_all_freed());
});

munit_case(RUN, test_partial_null, {
    snek_object_t *x = new_snek_integer(1);
    snek_object_t *vec = new_snek_vector3(x, NULL, NULL);
    assert_null(vec, "Should return NULL when any input is NULL");

    boot_free(x);
    assert(boot_all_freed());
});

munit_case(RUN, test_vec_multiple_objects, {
    snek_object_t *x = new_snek_integer(1);
    snek_object_t *y = new_snek_integer(2);
    snek_object_t *z = new_snek_integer(3);
    snek_object_t *vec = new_snek_vector3(x, y, z);

    assert_not_null(vec, "Should allocate a new object");
    assert_int(vec->kind, ==, VECTOR3, "kind should be VECTOR3");

    // Vectors should store references, not copies
    assert_ptr(x, ==, vec->data.v_vector3.x, "Should reference x");
    assert_ptr(y, ==, vec->data.v_vector3.y, "Should reference y");
    assert_ptr(z, ==, vec->data.v_vector3.z, "Should reference z");

    // Check values through the vector
    assert_int(vec->data.v_vector3.x->data.v_int, ==, 1, "x should be 1");
    assert_int(vec->data.v_vector3.y->data.v_int, ==, 2, "y should be 2");
    assert_int(vec->data.v_vector3.z->data.v_int, ==, 3, "z should be 3");

    boot_free(x);
    boot_free(y);
    boot_free(z);
    boot_free(vec);
    assert(boot_all_freed());
});

munit_case(RUN, test_vec_same_object, {
    snek_object_t *i = new_snek_integer(1);
    snek_object_t *vec = new_snek_vector3(i, i, i);

    assert_not_null(vec, "Should allocate a new object");

    // All components point to the same object
    assert_ptr(i, ==, vec->data.v_vector3.x, "Should reference x");
    assert_ptr(i, ==, vec->data.v_vector3.y, "Should reference y");
    assert_ptr(i, ==, vec->data.v_vector3.z, "Should reference z");

    // Modifying the original affects all components
    i->data.v_int = 42;
    assert_int(vec->data.v_vector3.x->data.v_int, ==, 42, "x should update");
    assert_int(vec->data.v_vector3.y->data.v_int, ==, 42, "y should update");
    assert_int(vec->data.v_vector3.z->data.v_int, ==, 42, "z should update");

    boot_free(i);
    boot_free(vec);
    assert(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/returns_null", test_returns_null),
        munit_test("/partial_null", test_partial_null),
        munit_test("/multiple_objects", test_vec_multiple_objects),
        munit_test("/same_object", test_vec_same_object),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("snek-vector3", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
