# Pros and Cons of GC Strategies

## Learning Objective

Compare reference counting and mark-and-sweep garbage collection strategies, understanding when each approach is appropriate.

## Concept Explanation

### Reference Counting

**How it works**: Each object tracks how many references point to it. When the count reaches zero, the object is freed immediately.

**Pros**:
- Simple to implement
- Deterministic - objects are freed immediately when no longer needed
- Low latency - no "stop the world" pauses
- Good for real-time systems

**Cons**:
- Cannot handle cycles (as we saw in the previous lesson)
- Overhead on every pointer assignment (increment/decrement)
- Cache unfriendly - refcount updates scattered across memory

### Mark and Sweep

**How it works**: Periodically pause execution, mark all reachable objects from roots, then sweep (free) unmarked objects.

**Pros**:
- Handles cycles correctly
- No overhead on pointer assignments
- Can be optimized with generational collection

**Cons**:
- "Stop the world" pauses during collection
- Non-deterministic - objects may live longer than necessary
- More complex to implement
- Requires tracking all allocated objects

### The Virtual Machine Approach

To implement mark-and-sweep, we need a **Virtual Machine (VM)** that:
1. Tracks all allocated objects
2. Maintains a stack of "frames" representing function calls
3. Knows which objects are "roots" (directly accessible from the program)

```c
typedef struct VirtualMachine {
    my_stack_t *frames;   // Stack frames (function calls)
    my_stack_t *objects;  // All allocated objects
} vm_t;
```

### Why a VM?

In a real language runtime:
- The VM executes bytecode instructions
- Each function call creates a new "frame" on the stack
- Local variables in each frame are "roots" for garbage collection
- When a frame is popped, its local variables are no longer roots

## Your Task

In this lesson, we introduce the VM structure that will manage our objects.

1. Open `vm.c`
2. Implement `vm_new()` to create a new VM with empty stacks
3. Implement `vm_free()` to clean up the VM
4. Run the tests to verify

## Files to Modify

- `vm.c` - Implement vm_new and vm_free

## Hints

- Use `stack_new(8)` to create stacks with initial capacity of 8
- Remember to free both stacks and the VM itself in vm_free
- Use `boot_malloc` and `boot_free` for memory tracking
