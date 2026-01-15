# Lesson 06-06: malloc

## Learning Objective

Learn how to use `malloc()` to allocate memory on the heap.

## Concept Explanation

`malloc` (memory allocate) requests memory from the heap:

```c
#include <stdlib.h>

void* malloc(size_t size);  // Returns pointer to allocated memory
```

### Basic Usage

```c
// Allocate space for one int
int* num = (int*)malloc(sizeof(int));
*num = 42;

// Allocate space for an array
int* arr = (int*)malloc(10 * sizeof(int));
for (int i = 0; i < 10; i++) {
    arr[i] = i * 2;
}
```

### Important Points

1. **Always check for NULL**: malloc returns NULL if allocation fails
```c
int* ptr = malloc(sizeof(int));
if (ptr == NULL) {
    // Handle allocation failure
    return NULL;
}
```

2. **Use sizeof**: Don't hardcode sizes
```c
// GOOD
int* arr = malloc(n * sizeof(int));

// BAD - assumes int is 4 bytes
int* arr = malloc(n * 4);
```

3. **Cast is optional in C** (but required in C++)
```c
int* ptr = malloc(sizeof(int));      // OK in C
int* ptr = (int*)malloc(sizeof(int)); // Also OK, required in C++
```

## Your Task

1. Open `exercise.c`
2. Implement `allocate_scalar_array()` that:
   - Allocates an array of integers on the heap
   - Fills it with values: `i * multiplier` for each index i
   - Returns NULL if allocation fails or size is too large

## Files to Modify

- `exercise.c` - Implement the allocate_scalar_array function

## Expected Behavior

- `allocate_scalar_array(5, 2)` returns array [0, 2, 4, 6, 8]
- Returns NULL for very large allocations (100 MB+)

## Hints

- Use `malloc(size * sizeof(int))` to allocate
- Check if malloc returns NULL
- Fill the array with a loop: `array[i] = i * multiplier`
