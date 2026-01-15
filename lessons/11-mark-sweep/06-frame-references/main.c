#include <stdio.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "sneknew.h"
#include "vm.h"

munit_case(RUN, test_one_ref, {
    vm_t *vm = vm_new();
    frame_t *frame = vm_new_frame(vm);

    snek_object_t *lanes_wpm = new_snek_integer(vm, 9);
    frame_reference_object(frame, lanes_wpm);

    assert_int(frame->references->count, ==, 1, "Only one reference");
    assert_ptr_equal(lanes_wpm, frame->references->data[0], "Refs lanes_wpm");

    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_multi_ref, {
    vm_t *vm = vm_new();
    frame_t *frame = vm_new_frame(vm);

    snek_object_t *lanes_wpm = new_snek_integer(vm, 9);
    snek_object_t *teej_wpm = new_snek_integer(vm, 160);
    frame_reference_object(frame, lanes_wpm);
    frame_reference_object(frame, teej_wpm);

    assert_int(frame->references->count, ==, 2, "Two references");
    assert_ptr_equal(lanes_wpm, frame->references->data[0], "Refs lanes_wpm");
    assert_ptr_equal(teej_wpm, frame->references->data[1], "Refs teej_wpm");

    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_multiple_frames, {
    vm_t *vm = vm_new();
    frame_t *frame1 = vm_new_frame(vm);
    frame_t *frame2 = vm_new_frame(vm);

    snek_object_t *obj1 = new_snek_integer(vm, 1);
    snek_object_t *obj2 = new_snek_integer(vm, 2);
    snek_object_t *obj3 = new_snek_integer(vm, 3);

    frame_reference_object(frame1, obj1);
    frame_reference_object(frame2, obj2);
    frame_reference_object(frame2, obj3);

    assert_int(frame1->references->count, ==, 1, "Frame 1 has one ref");
    assert_int(frame2->references->count, ==, 2, "Frame 2 has two refs");

    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_same_object_multiple_frames, {
    vm_t *vm = vm_new();
    frame_t *frame1 = vm_new_frame(vm);
    frame_t *frame2 = vm_new_frame(vm);

    snek_object_t *shared = new_snek_string(vm, "shared");
    frame_reference_object(frame1, shared);
    frame_reference_object(frame2, shared);

    assert_ptr_equal(frame1->references->data[0], shared, "frame1 refs shared");
    assert_ptr_equal(frame2->references->data[0], shared, "frame2 refs shared");

    vm_free(vm);
    assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/one_ref", test_one_ref),
        munit_test("/multi_ref", test_multi_ref),
        munit_test("/multiple_frames", test_multiple_frames),
        munit_test("/shared_object", test_same_object_multiple_frames),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("frame-references", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
