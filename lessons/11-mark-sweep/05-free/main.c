#include <stdio.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "sneknew.h"
#include "vm.h"

munit_case(RUN, test_free_integer, {
    vm_t *vm = vm_new();
    new_snek_integer(vm, 5);
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_free_string, {
    vm_t *vm = vm_new();
    new_snek_string(vm, "hello");
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_free_array, {
    vm_t *vm = vm_new();
    new_snek_array(vm, 5);
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_free_vector, {
    vm_t *vm = vm_new();
    snek_object_t *x = new_snek_integer(vm, 1);
    snek_object_t *y = new_snek_integer(vm, 2);
    snek_object_t *z = new_snek_integer(vm, 3);
    new_snek_vector3(vm, x, y, z);
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_frames_are_freed, {
    vm_t *vm = vm_new();
    vm_new_frame(vm);
    vm_new_frame(vm);
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_mixed_objects, {
    vm_t *vm = vm_new();
    new_snek_integer(vm, 42);
    new_snek_float(vm, 3.14);
    new_snek_string(vm, "test");
    new_snek_array(vm, 3);
    vm_free(vm);
    assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/free_integer", test_free_integer),
        munit_test("/free_string", test_free_string),
        munit_test("/free_array", test_free_array),
        munit_test("/free_vector", test_free_vector),
        munit_test("/frames_freed", test_frames_are_freed),
        munit_test("/mixed_objects", test_mixed_objects),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("free", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
