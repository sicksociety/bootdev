# Handling Cycles

## Learning Objective

Understand why reference counting alone cannot handle circular references, and why we need a more sophisticated garbage collection approach.

## Concept Explanation

Reference counting works great for most cases, but it has a fatal flaw: **circular references**.

### The Cycle Problem

Consider two arrays that reference each other:

```c
snek_object_t *first = new_snek_array(1);   // first.refcount = 1
snek_object_t *second = new_snek_array(1);  // second.refcount = 1

snek_array_set(first, 0, second);   // second.refcount = 2
snek_array_set(second, 0, first);   // first.refcount = 2
```

Now we have a cycle: `first -> second -> first`

### What Happens When We Release?

```c
refcount_dec(first);   // first.refcount = 1 (still > 0, not freed)
refcount_dec(second);  // second.refcount = 1 (still > 0, not freed)
```

Both objects still have refcount = 1 because they reference each other! Neither will ever be freed, even though nothing else in the program can access them.

### Memory Leak!

```
first (refcount=1) ──────► second (refcount=1)
        ▲                         │
        └─────────────────────────┘
```

This is a **memory leak**. The objects are unreachable from the program, but they keep each other alive forever.

### Why This Matters

Cycles are common in real programs:
- Doubly-linked lists (prev/next pointers)
- Parent-child relationships (parent points to child, child points to parent)
- Graph structures
- Callback systems

### The Solution: Mark and Sweep

To handle cycles, we need a different approach called **mark-and-sweep**:

1. **Mark**: Start from "root" objects (those directly accessible from the program) and mark everything reachable
2. **Sweep**: Free everything that wasn't marked

This approach can detect that our cycle is unreachable and free both objects.

## Your Task

This lesson demonstrates the cycle problem. The test creates a cycle and shows that after decrementing both refcounts, both objects still have refcount = 1.

1. Open `snekobject.c`
2. Review the existing implementation
3. Run the tests to see the cycle problem in action

## Files to Review

- `snekobject.h` - Object structure with refcount
- `snekobject.c` - Reference counting implementation
- `main.c` - Test demonstrating the cycle problem

## Hints

- The test doesn't expect you to fix the cycle problem yet
- It just demonstrates that refcounting leaves both objects with refcount = 1
- In the following lessons, we'll build a mark-and-sweep collector to solve this
