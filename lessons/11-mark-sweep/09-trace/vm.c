#include "bootlib.h"
#include "vm.h"
#include "stack.h"

// TODO: Implement trace
// 1. Create a worklist (gray_objects) using stack_new(8)
// 2. Add all currently marked objects to the worklist
// 3. While worklist is not empty:
//    - Pop an object
//    - Call trace_blacken_object on it
// 4. Free the worklist

void trace(vm_t *vm) {
    // Your implementation here
}

// TODO: Implement trace_blacken_object
// Mark all objects that this object references:
// - INTEGER, FLOAT, STRING: no references
// - VECTOR3: mark x, y, z components
// - ARRAY: mark all elements

void trace_blacken_object(my_stack_t *gray_objects, snek_object_t *obj) {
    // Your implementation here
}

// TODO: Implement trace_mark_object
// 1. If obj is NULL or already marked, return
// 2. Mark the object
// 3. Add it to the gray_objects worklist

void trace_mark_object(my_stack_t *gray_objects, snek_object_t *obj) {
    // Your implementation here
}

// don't touch below this line

void mark(vm_t *vm) {
    for (size_t i = 0; i < vm->frames->count; i++) {
        frame_t *frame = vm->frames->data[i];
        for (size_t j = 0; j < frame->references->count; j++) {
            snek_object_t *obj = frame->references->data[j];
            obj->is_marked = true;
        }
    }
}

void frame_reference_object(frame_t *frame, snek_object_t *obj) {
    stack_push(frame->references, obj);
}

vm_t *vm_new(void) {
    vm_t *vm = boot_malloc(sizeof(vm_t));
    if (vm == NULL) return NULL;

    vm->frames = stack_new(8);
    vm->objects = stack_new(8);
    return vm;
}

void vm_free(vm_t *vm) {
    for (size_t i = 0; i < vm->frames->count; i++) {
        frame_free(vm->frames->data[i]);
    }
    stack_free(vm->frames);

    for (size_t i = 0; i < vm->objects->count; i++) {
        snek_object_free(vm->objects->data[i]);
    }
    stack_free(vm->objects);

    boot_free(vm);
}

void vm_frame_push(vm_t *vm, frame_t *frame) {
    stack_push(vm->frames, frame);
}

frame_t *vm_new_frame(vm_t *vm) {
    frame_t *frame = boot_malloc(sizeof(frame_t));
    frame->references = stack_new(8);

    vm_frame_push(vm, frame);
    return frame;
}

void frame_free(frame_t *frame) {
    stack_free(frame->references);
    boot_free(frame);
}

void vm_track_object(vm_t *vm, snek_object_t *obj) {
    stack_push(vm->objects, obj);
}
