# The Mark Phase

## Learning Objective

Implement the mark phase of garbage collection, which marks all objects directly referenced by stack frames.

## Concept Explanation

### What is Marking?

The mark phase identifies "root" objects - those directly referenced by active stack frames. These are the starting points for determining what's reachable.

### The Mark Function

```c
void mark(vm_t *vm) {
    // For each frame in the VM
    for (int i = 0; i < vm->frames->count; i++) {
        frame_t *frame = vm->frames->data[i];
        
        // For each reference in the frame
        for (int j = 0; j < frame->references->count; j++) {
            snek_object_t *obj = frame->references->data[j];
            obj->is_marked = true;
        }
    }
}
```

### What Gets Marked?

Only objects **directly** referenced by frames get marked in this phase:

```c
frame_t *frame = vm_new_frame(vm);

snek_object_t *x = new_snek_integer(vm, 1);
snek_object_t *y = new_snek_integer(vm, 2);
snek_object_t *z = new_snek_integer(vm, 3);
snek_object_t *vec = new_snek_vector3(vm, x, y, z);

frame_reference_object(frame, vec);  // Only vec is referenced

mark(vm);
// vec->is_marked = true
// x->is_marked = false (not directly referenced)
// y->is_marked = false
// z->is_marked = false
```

### Why Not Mark Everything Reachable?

The mark phase only marks direct references. The **trace** phase (next lesson) will follow references inside objects to mark everything reachable.

This separation makes the algorithm clearer:
1. **Mark**: Find roots
2. **Trace**: Follow references from roots
3. **Sweep**: Free unmarked objects

## Your Task

1. Open `vm.c`
2. Implement `mark()`:
   - Iterate through all frames in vm->frames
   - For each frame, iterate through its references
   - Set is_marked = true for each referenced object
3. Run the tests to verify

## Files to Modify

- `vm.c` - Implement the mark function

## Hints

- Use nested loops: outer for frames, inner for references
- Cast `vm->frames->data[i]` to `frame_t *`
- Cast `frame->references->data[j]` to `snek_object_t *`
- Just set `obj->is_marked = true`
