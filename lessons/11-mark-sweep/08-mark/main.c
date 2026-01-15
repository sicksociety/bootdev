#include <stdio.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "sneknew.h"
#include "vm.h"

munit_case(RUN, test_single_frame, {
    vm_t *vm = vm_new();
    frame_t *frame = vm_new_frame(vm);

    snek_object_t *teej_skill = new_snek_integer(vm, 420);
    snek_object_t *lane_skill = new_snek_string(vm, "issues");

    mark(vm);
    // Should not be marked because not in frame
    assert_false(teej_skill->is_marked);
    assert_false(lane_skill->is_marked);

    frame_reference_object(frame, teej_skill);
    frame_reference_object(frame, lane_skill);

    // After adding and marking, should be marked
    mark(vm);
    assert_true(teej_skill->is_marked);
    assert_true(lane_skill->is_marked);

    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_multi_frame, {
    vm_t *vm = vm_new();
    frame_t *frame = vm_new_frame(vm);
    frame_t *frame2 = vm_new_frame(vm);

    snek_object_t *teej_skill = new_snek_integer(vm, 420);
    snek_object_t *lane_skill = new_snek_string(vm, "issues");
    snek_object_t *prime_skill = new_snek_string(vm, "infinite");

    frame_reference_object(frame, teej_skill);
    frame_reference_object(frame, lane_skill);
    frame_reference_object(frame2, prime_skill);
    mark(vm);

    assert_true(teej_skill->is_marked);
    assert_true(lane_skill->is_marked);
    assert_true(prime_skill->is_marked);

    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_unreferenced_not_marked, {
    vm_t *vm = vm_new();
    frame_t *frame = vm_new_frame(vm);

    snek_object_t *referenced = new_snek_integer(vm, 1);
    snek_object_t *unreferenced = new_snek_integer(vm, 2);

    frame_reference_object(frame, referenced);
    mark(vm);

    assert_true(referenced->is_marked);
    assert_false(unreferenced->is_marked);

    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_nested_not_marked, {
    vm_t *vm = vm_new();
    frame_t *frame = vm_new_frame(vm);

    snek_object_t *x = new_snek_integer(vm, 1);
    snek_object_t *y = new_snek_integer(vm, 2);
    snek_object_t *z = new_snek_integer(vm, 3);
    snek_object_t *vec = new_snek_vector3(vm, x, y, z);

    // Only reference the vector, not its components
    frame_reference_object(frame, vec);
    mark(vm);

    // Vector is marked, but components are not (mark doesn't trace)
    assert_true(vec->is_marked);
    assert_false(x->is_marked);
    assert_false(y->is_marked);
    assert_false(z->is_marked);

    vm_free(vm);
    assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/single_frame", test_single_frame),
        munit_test("/multi_frame", test_multi_frame),
        munit_test("/unreferenced", test_unreferenced_not_marked),
        munit_test("/nested_not_marked", test_nested_not_marked),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("mark", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
