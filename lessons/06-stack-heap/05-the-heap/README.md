# Lesson 06-05: The Heap

## Learning Objective

Understand what the heap is and when to use heap allocation.

## Concept Explanation

The **heap** is a region of memory for dynamic allocation:
- Memory persists until explicitly freed
- Can allocate any size at runtime
- Must be manually managed (malloc/free)

### Stack vs Heap

| Feature | Stack | Heap |
|---------|-------|------|
| Allocation | Automatic | Manual (malloc) |
| Deallocation | Automatic | Manual (free) |
| Size | Fixed, small | Large, flexible |
| Speed | Fast | Slower |
| Lifetime | Function scope | Until freed |

### When to Use Heap

```c
// Use heap when:
// 1. Data must outlive the function
char* create_message() {
    char* msg = malloc(100);
    strcpy(msg, "Hello!");
    return msg;  // Safe - heap memory persists!
}

// 2. Size is unknown at compile time
int* create_array(int size) {
    return malloc(size * sizeof(int));
}

// 3. Data is too large for stack
int* huge_array = malloc(1000000 * sizeof(int));
```

### Basic Heap Usage

```c
#include <stdlib.h>

// Allocate
int* ptr = malloc(sizeof(int));
*ptr = 42;

// Use
printf("%d\n", *ptr);

// Free (IMPORTANT!)
free(ptr);
```

## Your Task

1. Open `exercise.c`
2. Implement `get_full_greeting()` that:
   - Allocates memory on the heap
   - Combines greeting and name into one string
   - Returns the heap-allocated string

## Files to Modify

- `exercise.c` - Implement the get_full_greeting function

## Expected Behavior

- `get_full_greeting("Hello", "Alice", 20)` returns "Hello Alice"
- The returned string is heap-allocated (caller must free it)

## Hints

- Use `malloc(size * sizeof(char))` to allocate
- Use `snprintf(buffer, size, "%s %s", greeting, name)` to format
- The caller is responsible for calling `free()` on the result
