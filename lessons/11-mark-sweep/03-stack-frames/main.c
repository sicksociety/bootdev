#include <stdio.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "vm.h"

munit_case(RUN, test_vm_new_frame, {
    vm_t *vm = vm_new();
    vm_new_frame(vm);
    assert_int(vm->frames->count, ==, 1, "frame was pushed");
    vm_free(vm);
});

munit_case(RUN, test_frame_has_references, {
    vm_t *vm = vm_new();
    frame_t *frame = vm_new_frame(vm);
    assert_ptr_not_null(frame->references, "frame->references must be allocated");
    assert_int(frame->references->count, ==, 0, "references stack should start empty");
    assert_true(frame->references->capacity > 0);
    assert_ptr_not_null(frame->references->data, "references stack backing array must be allocated");
    vm_free(vm);
});

munit_case(RUN, test_frames_are_freed, {
    vm_t *vm = vm_new();
    vm_new_frame(vm);
    vm_free(vm);
    assert_true(boot_all_freed());
});

munit_case(RUN, test_multiple_frames, {
    vm_t *vm = vm_new();
    vm_new_frame(vm);
    vm_new_frame(vm);
    vm_new_frame(vm);
    assert_int(vm->frames->count, ==, 3, "three frames were pushed");
    vm_free(vm);
    assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/new_frame", test_vm_new_frame),
        munit_test("/frame_references", test_frame_has_references),
        munit_test("/frames_freed", test_frames_are_freed),
        munit_test("/multiple_frames", test_multiple_frames),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("stack-frames", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
