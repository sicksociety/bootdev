#ifndef VM_H
#define VM_H

#pragma once
#include "snekobject.h"
#include "stack.h"

typedef struct VirtualMachine {
    my_stack_t *frames;
    my_stack_t *objects;
} vm_t;

typedef struct StackFrame {
    my_stack_t *references;
} frame_t;

vm_t *vm_new(void);
void vm_free(vm_t *vm);
void vm_track_object(vm_t *vm, snek_object_t *obj);
void vm_collect_garbage(vm_t *vm);

void vm_frame_push(vm_t *vm, frame_t *frame);
frame_t *vm_frame_pop(vm_t *vm);
frame_t *vm_new_frame(vm_t *vm);

void frame_free(frame_t *frame);
void frame_reference_object(frame_t *frame, snek_object_t *obj);

void mark(vm_t *vm);
void trace(vm_t *vm);
void trace_blacken_object(my_stack_t *gray_objects, snek_object_t *obj);
void trace_mark_object(my_stack_t *gray_objects, snek_object_t *obj);
void sweep(vm_t *vm);

#endif // VM_H
