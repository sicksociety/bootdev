# The Trace Phase

## Learning Objective

Implement the trace phase of garbage collection, which follows references from marked objects to mark all reachable objects.

## Concept Explanation

### Why Trace?

The mark phase only marks objects directly referenced by frames. But what about objects inside those objects?

```c
snek_object_t *vec = new_snek_vector3(vm, x, y, z);
frame_reference_object(frame, vec);

mark(vm);
// vec is marked, but x, y, z are NOT marked yet!
```

The trace phase follows references to mark everything reachable.

### The Tri-Color Abstraction

We use a "tri-color" model:
- **White**: Not yet seen (unmarked)
- **Gray**: Seen but not processed (marked, in worklist)
- **Black**: Fully processed (marked, references traced)

### The Algorithm

```c
void trace(vm_t *vm) {
    // Create a worklist of "gray" objects
    my_stack_t *gray_objects = stack_new(8);
    
    // Add all marked objects to the worklist
    for (int i = 0; i < vm->objects->count; i++) {
        snek_object_t *obj = vm->objects->data[i];
        if (obj->is_marked) {
            stack_push(gray_objects, obj);
        }
    }
    
    // Process until worklist is empty
    while (gray_objects->count > 0) {
        snek_object_t *obj = stack_pop(gray_objects);
        trace_blacken_object(gray_objects, obj);
    }
    
    stack_free(gray_objects);
}
```

### Blackening an Object

"Blackening" means marking all objects this object references:

```c
void trace_blacken_object(my_stack_t *gray_objects, snek_object_t *obj) {
    switch (obj->kind) {
        case INTEGER:
        case FLOAT:
        case STRING:
            // No references to trace
            break;
        case VECTOR3:
            trace_mark_object(gray_objects, obj->data.v_vector3.x);
            trace_mark_object(gray_objects, obj->data.v_vector3.y);
            trace_mark_object(gray_objects, obj->data.v_vector3.z);
            break;
        case ARRAY:
            for (int i = 0; i < obj->data.v_array.size; i++) {
                trace_mark_object(gray_objects, obj->data.v_array.elements[i]);
            }
            break;
    }
}
```

### Marking During Trace

```c
void trace_mark_object(my_stack_t *gray_objects, snek_object_t *obj) {
    if (obj == NULL || obj->is_marked) return;
    
    obj->is_marked = true;
    stack_push(gray_objects, obj);  // Add to worklist
}
```

## Your Task

1. Open `vm.c`
2. Implement `trace()`, `trace_blacken_object()`, and `trace_mark_object()`
3. Run the tests to verify nested objects are marked

## Files to Modify

- `vm.c` - Implement the trace functions

## Hints

- Create a temporary stack for gray objects
- Only add unmarked objects to the worklist
- Don't forget to free the gray_objects stack at the end
- Handle NULL pointers in array elements
