# Reference Counting Review

## Learning Objective

Review and consolidate your understanding of reference counting as a garbage collection strategy.

## Concept Review

### The Reference Counting Lifecycle

1. **Creation**: Objects start with refcount = 1
2. **Sharing**: Increment refcount when creating new references
3. **Release**: Decrement refcount when removing references
4. **Cleanup**: Free memory when refcount reaches 0

```c
// 1. Creation
snek_object_t *obj = new_snek_integer(42);  // refcount = 1

// 2. Sharing
refcount_inc(obj);  // refcount = 2

// 3. Release
refcount_dec(obj);  // refcount = 1

// 4. Cleanup (when last reference is released)
refcount_dec(obj);  // refcount = 0 -> FREE!
```

### Key Functions

| Function | Purpose |
|----------|---------|
| `_new_snek_object()` | Allocate and initialize refcount to 1 |
| `refcount_inc(obj)` | Increment refcount (new reference) |
| `refcount_dec(obj)` | Decrement refcount (release reference) |
| `refcount_free(obj)` | Free object and its resources |

### Composite Objects

For objects containing other objects (vectors, arrays):

- **On creation**: Increment refcount of contained objects
- **On modification**: Decrement old, increment new
- **On free**: Decrement refcount of all contained objects

### Why Reference Counting Works

The key insight is that `refcount_dec` doesn't just decrement - it also triggers `refcount_free` when the count hits zero. This creates a cascade effect:

```c
// When vec is freed, it decrements x, y, z
// If x, y, z have no other references, they're freed too!
refcount_dec(vec);
```

### Limitations

Reference counting can't handle **circular references**:

```c
// A references B, B references A
// Both have refcount > 0 forever!
// This is a memory leak
```

We'll address this in Chapter 11 with mark-and-sweep.

## Your Task

This is a review lesson. Answer the quiz question in main.c to verify your understanding.

## Quiz Question

Why doesn't a function like `snek_add(a, b)` that creates a new object need to worry about garbage collecting the result?

Think about it, then check the answer in main.c.
