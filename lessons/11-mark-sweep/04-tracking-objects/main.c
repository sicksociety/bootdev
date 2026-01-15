#include <stdio.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "sneknew.h"
#include "snekobject.h"
#include "vm.h"

munit_case(RUN, test_new_object, {
    vm_t *vm = vm_new();
    snek_object_t *obj = new_snek_integer(vm, 5);
    assert_int(obj->kind, ==, INTEGER, "kind must be INTEGER");
    assert_ptr_equal(vm->objects->data[0], obj, "object must be tracked");
    boot_free(obj);
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_vm_new, {
    vm_t *vm = vm_new();
    assert_ptr_not_null(vm->frames, "frames must not be NULL");
    assert_ptr_not_null(vm->objects, "objects must not be NULL");
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_frames_are_freed, {
    vm_t *vm = vm_new();
    vm_new_frame(vm);
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_multiple_objects_tracked, {
    vm_t *vm = vm_new();
    snek_object_t *a = new_snek_integer(vm, 1);
    snek_object_t *b = new_snek_float(vm, 2.5);
    snek_object_t *c = new_snek_string(vm, "hello");

    assert_int(vm->objects->count, ==, 3, "three objects tracked");
    assert_ptr_equal(vm->objects->data[0], a, "first object");
    assert_ptr_equal(vm->objects->data[1], b, "second object");
    assert_ptr_equal(vm->objects->data[2], c, "third object");

    boot_free(a);
    boot_free(b);
    boot_free(c->data.v_string);
    boot_free(c);
    vm_free(vm);
    assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/new_object", test_new_object),
        munit_test("/vm_new", test_vm_new),
        munit_test("/frames_freed", test_frames_are_freed),
        munit_test("/multiple_tracked", test_multiple_objects_tracked),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("tracking-objects", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
