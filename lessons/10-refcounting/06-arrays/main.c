#include <stdio.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_array_set, {
    snek_object_t *foo = new_snek_integer(1);

    snek_object_t *array = new_snek_array(1);
    snek_array_set(array, 0, foo);
    assert_int(foo->refcount, ==, 2, "foo is now referenced by array");

    assert_false(boot_is_freed(foo));

    refcount_dec(foo);
    refcount_dec(array);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_array_free, {
    snek_object_t *foo = new_snek_integer(1);
    snek_object_t *bar = new_snek_integer(2);
    snek_object_t *baz = new_snek_integer(3);

    snek_object_t *array = new_snek_array(2);
    snek_array_set(array, 0, foo);
    snek_array_set(array, 1, bar);
    assert_int(foo->refcount, ==, 2, "foo is now referenced by array");
    assert_int(bar->refcount, ==, 2, "bar is now referenced by array");
    assert_int(baz->refcount, ==, 1, "baz is not yet referenced by array");

    // foo is still referenced in the array, so it should not be freed
    refcount_dec(foo);
    assert_false(boot_is_freed(foo));

    // Overwrite index 0, which is foo, with baz
    // Now foo is not referenced by array, so it should be freed
    snek_array_set(array, 0, baz);
    assert_true(boot_is_freed(foo));

    refcount_dec(bar);
    refcount_dec(baz);
    refcount_dec(array);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_vector3_refcounting, {
    snek_object_t *foo = new_snek_integer(1);
    snek_object_t *bar = new_snek_integer(2);
    snek_object_t *baz = new_snek_integer(3);

    snek_object_t *vec = new_snek_vector3(foo, bar, baz);
    assert_int(foo->refcount, ==, 2, "foo is now referenced by vec");
    assert_int(bar->refcount, ==, 2, "bar is now referenced by vec");
    assert_int(baz->refcount, ==, 2, "baz is now referenced by vec");

    // foo is still referenced in the vec, so it should not be freed
    refcount_dec(foo);
    assert_false(boot_is_freed(foo));

    refcount_dec(vec);
    assert_true(boot_is_freed(foo));

    // bar and baz are still alive, they have the original reference still
    assert_false(boot_is_freed(bar));
    assert_false(boot_is_freed(baz));

    // Decrement the last reference to the objects, so they will be freed
    refcount_dec(bar);
    refcount_dec(baz);

    assert_true(boot_all_freed());
});

munit_case(RUN, test_int_has_refcount, {
    snek_object_t *obj = new_snek_integer(10);
    assert_int(obj->refcount, ==, 1, "Refcount should be 1 on creation");
    boot_free(obj);
});

munit_case(RUN, test_inc_refcount, {
    snek_object_t *obj = new_snek_float(4.20);
    assert_int(obj->refcount, ==, 1, "Refcount should be 1 on creation");

    refcount_inc(obj);
    assert_int(obj->refcount, ==, 2, "Refcount should be incremented");

    boot_free(obj);
});

munit_case(RUN, test_dec_refcount, {
    snek_object_t *obj = new_snek_float(4.20);

    refcount_inc(obj);
    assert_int(obj->refcount, ==, 2, "Refcount should be incremented");

    refcount_dec(obj);
    assert_int(obj->refcount, ==, 1, "Refcount should be decremented");

    assert_false(boot_is_freed(obj));

    // Object is still alive, so we will free manually
    boot_free(obj);
});

munit_case(RUN, test_refcount_free_is_called, {
    snek_object_t *obj = new_snek_float(4.20);

    refcount_inc(obj);
    assert_int(obj->refcount, ==, 2, "Refcount should be incremented");

    refcount_dec(obj);
    assert_int(obj->refcount, ==, 1, "Refcount should be decremented");

    refcount_dec(obj);
    assert_true(boot_is_freed(obj));
    assert_true(boot_all_freed());
});

munit_case(RUN, test_allocated_string_is_freed, {
    snek_object_t *obj = new_snek_string("Hello World!");

    refcount_inc(obj);
    assert_int(obj->refcount, ==, 2, "Refcount should be incremented");

    refcount_dec(obj);
    assert_int(obj->refcount, ==, 1, "Refcount should be decremented");
    assert_string_equal(obj->data.v_string, "Hello World!", "String valid");

    refcount_dec(obj);
    assert_true(boot_is_freed(obj));
    assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/array_set", test_array_set),
        munit_test("/array_free", test_array_free),
        munit_test("/has_refcount", test_int_has_refcount),
        munit_test("/inc_refcount", test_inc_refcount),
        munit_test("/dec_refcount", test_dec_refcount),
        munit_test("/free_refcount", test_refcount_free_is_called),
        munit_test("/string_freed", test_allocated_string_is_freed),
        munit_test("/vector3", test_vector3_refcounting),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("arrays", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
