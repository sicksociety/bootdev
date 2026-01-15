# Frame References

## Learning Objective

Learn how to register objects as "roots" by adding them to a stack frame's references.

## Concept Explanation

### What are Frame References?

When a function uses an object, it needs to tell the garbage collector "I'm using this!" Otherwise, the GC might free it while the function is still running.

Frame references are how we mark objects as "in use":

```c
frame_t *frame = vm_new_frame(vm);
snek_object_t *x = new_snek_integer(vm, 42);
frame_reference_object(frame, x);  // "I'm using x!"
```

### Why This Matters

During garbage collection:
1. **Mark phase**: Start from frame references (roots) and mark reachable objects
2. **Sweep phase**: Free unmarked objects

If an object isn't referenced by any frame, it's garbage!

### The Reference Function

```c
void frame_reference_object(frame_t *frame, snek_object_t *obj) {
    if (frame == NULL || obj == NULL) return;
    stack_push(frame->references, obj);
}
```

### Example: Function Scope

```c
void my_function(vm_t *vm) {
    frame_t *frame = vm_new_frame(vm);
    
    // Create objects and reference them
    snek_object_t *a = new_snek_integer(vm, 1);
    snek_object_t *b = new_snek_integer(vm, 2);
    frame_reference_object(frame, a);
    frame_reference_object(frame, b);
    
    // a and b are now roots - won't be collected
    
    // When function returns, frame is popped
    // a and b are no longer roots
}
```

### Multiple References

An object can be referenced by multiple frames:

```c
frame_reference_object(frame1, obj);
frame_reference_object(frame2, obj);
// obj is safe as long as either frame exists
```

## Your Task

1. Open `vm.c`
2. Implement `frame_reference_object()`:
   - Handle NULL frame or obj gracefully
   - Push the object onto frame->references
3. Run the tests to verify

## Files to Modify

- `vm.c` - Implement frame_reference_object

## Hints

- Check for NULL before doing anything
- Use `stack_push(frame->references, obj)`
- The function doesn't return anything (void)
