#include <stdio.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "sneknew.h"
#include "vm.h"

munit_case(RUN, test_field_exists, {
    vm_t *vm = vm_new();
    snek_object_t *lane_courses = new_snek_integer(vm, 20);
    snek_object_t *teej_courses = new_snek_integer(vm, 1);
    // Just accessing the field to verify it exists
    (void)lane_courses->is_marked;
    (void)teej_courses->is_marked;
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_marked_is_false, {
    vm_t *vm = vm_new();
    snek_object_t *lane_courses = new_snek_integer(vm, 20);
    snek_object_t *teej_courses = new_snek_integer(vm, 1);
    assert_false(lane_courses->is_marked);
    assert_false(teej_courses->is_marked);
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_all_types_unmarked, {
    vm_t *vm = vm_new();
    snek_object_t *i = new_snek_integer(vm, 42);
    snek_object_t *f = new_snek_float(vm, 3.14);
    snek_object_t *s = new_snek_string(vm, "test");
    snek_object_t *a = new_snek_array(vm, 2);
    snek_object_t *v = new_snek_vector3(vm, i, f, new_snek_integer(vm, 0));

    assert_false(i->is_marked);
    assert_false(f->is_marked);
    assert_false(s->is_marked);
    assert_false(a->is_marked);
    assert_false(v->is_marked);

    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_can_set_marked, {
    vm_t *vm = vm_new();
    snek_object_t *obj = new_snek_integer(vm, 42);
    
    assert_false(obj->is_marked);
    obj->is_marked = true;
    assert_true(obj->is_marked);
    obj->is_marked = false;
    assert_false(obj->is_marked);

    vm_free(vm);
    assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/field_exists", test_field_exists),
        munit_test("/marked_is_false", test_marked_is_false),
        munit_test("/all_types_unmarked", test_all_types_unmarked),
        munit_test("/can_set_marked", test_can_set_marked),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("mark-and-sweep", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
