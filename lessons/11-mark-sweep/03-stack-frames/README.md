# Stack Frames

## Learning Objective

Understand how stack frames work in a virtual machine and implement frame creation and management.

## Concept Explanation

### What is a Stack Frame?

In a virtual machine, each function call creates a **stack frame**. A frame contains:
- Local variables for that function
- References to objects used by that function

```c
typedef struct StackFrame {
    my_stack_t *references;  // Objects referenced by this frame
} frame_t;
```

### Why Frames Matter for GC

Stack frames are crucial for garbage collection because they define **roots**:
- Objects referenced by any active frame are "reachable"
- When a frame is popped (function returns), its references are no longer roots
- Unreferenced objects can then be collected

### Frame Lifecycle

```c
// Function call - create new frame
frame_t *frame = vm_new_frame(vm);

// Use objects in this function
snek_object_t *x = new_snek_integer(vm, 42);
frame_reference_object(frame, x);  // x is now a root

// Function returns - frame is popped
// x is no longer a root (may be collected if no other refs)
```

### The Call Stack

```
┌─────────────────┐
│  Frame 3 (top)  │  <- Current function
│  references: [] │
├─────────────────┤
│  Frame 2        │  <- Caller
│  references: [] │
├─────────────────┤
│  Frame 1        │  <- Main
│  references: [] │
└─────────────────┘
```

## Your Task

1. Open `vm.c`
2. Implement `vm_new_frame()`:
   - Allocate a new frame_t
   - Create its references stack
   - Push it onto vm->frames
   - Return the frame
3. Implement `frame_free()`:
   - Free the references stack
   - Free the frame itself
4. Run the tests to verify

## Files to Modify

- `vm.c` - Implement vm_new_frame and frame_free

## Hints

- Use `boot_malloc(sizeof(frame_t))` to allocate the frame
- Use `stack_new(8)` for the references stack
- Use `stack_push(vm->frames, frame)` to add the frame to the VM
- In frame_free, free the references stack before the frame itself
