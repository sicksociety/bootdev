# Lesson 06-07: free

## Learning Objective

Learn how to properly free heap-allocated memory to prevent memory leaks.

## Concept Explanation

Every `malloc` must have a matching `free`:

```c
#include <stdlib.h>

void free(void* ptr);  // Releases memory back to the system
```

### Basic Usage

```c
int* ptr = malloc(sizeof(int));
*ptr = 42;
// ... use ptr ...
free(ptr);  // Release the memory
```

### Memory Leaks

A **memory leak** occurs when you allocate memory but never free it:

```c
void leaky_function() {
    int* ptr = malloc(1000);
    // Oops! Never freed - memory leak!
}  // ptr goes out of scope, but memory is still allocated
```

### Common Mistakes

1. **Double free** - freeing the same memory twice
```c
free(ptr);
free(ptr);  // CRASH or undefined behavior!
```

2. **Use after free** - using memory after freeing it
```c
free(ptr);
*ptr = 10;  // UNDEFINED BEHAVIOR!
```

3. **Forgetting to free** - memory leak
```c
for (int i = 0; i < 1000; i++) {
    int* ptr = malloc(1000);
    // Never freed - leaks 1MB!
}
```

### Best Practice: Set to NULL after free

```c
free(ptr);
ptr = NULL;  // Prevents accidental use after free
```

## Your Task

1. Open `exercise.c`
2. Implement `allocate_and_free_lists()` that:
   - Allocates many lists in a loop
   - Frees each list before allocating the next
   - Returns the number of successful allocations

## Files to Modify

- `exercise.c` - Implement the function

## Expected Behavior

- Allocates 500 lists of 50000 integers each
- Frees each list immediately after use
- Returns 500 (all allocations successful)

## Hints

- Without free, you'd run out of memory quickly
- Always free before the pointer goes out of scope
- Use bootlib's `boot_malloc` and `boot_free` for tracking
