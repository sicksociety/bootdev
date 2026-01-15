# Lesson 07-06: Generic Swap

## Learning Objective

Learn how to create a generic swap function using void pointers and memcpy that works with any data type.

## Concept Explanation

By combining void pointers with `memcpy`, we can create a truly generic swap function that works with any type - integers, floats, strings, structs, anything!

### The Generic Swap Pattern

```c
void swap(void* a, void* b, size_t size) {
    void* temp = malloc(size);  // Allocate temp buffer
    memcpy(temp, a, size);      // Copy a to temp
    memcpy(a, b, size);         // Copy b to a
    memcpy(b, temp, size);      // Copy temp to b
    free(temp);                 // Clean up
}
```

### How memcpy Works

`memcpy(dest, src, n)` copies `n` bytes from `src` to `dest`:

```c
#include <string.h>

int x = 42;
int y;
memcpy(&y, &x, sizeof(int));  // y is now 42
```

### Why This Works for Any Type

Since we're copying raw bytes, the function doesn't need to know the actual type:

```c
// Works with integers
int a = 1, b = 2;
swap(&a, &b, sizeof(int));

// Works with structs
struct Point p1 = {1, 2}, p2 = {3, 4};
swap(&p1, &p2, sizeof(struct Point));

// Works with string pointers
char* s1 = "hello", *s2 = "world";
swap(&s1, &s2, sizeof(char*));
```

### Memory Safety

Always remember to:
1. Allocate the temporary buffer
2. Check for allocation failure
3. Free the temporary buffer when done

## Your Task

1. Open `exercise.c`
2. Implement `swap()` using void pointers and memcpy
3. Use `boot_malloc` and `boot_free` for memory tracking

## Files to Modify

- `exercise.c` - Implement the function (stub provided)

## Expected Behavior

```c
int i1 = 1234, i2 = 5678;
swap(&i1, &i2, sizeof(int));
// i1 == 5678, i2 == 1234

char* s1 = "hello", *s2 = "world";
swap(&s1, &s2, sizeof(char*));
// s1 == "world", s2 == "hello"
```

## Hints

- Use `boot_malloc(size)` to allocate the temporary buffer
- Use `memcpy(dest, src, size)` to copy bytes
- Don't forget to `boot_free(temp)` at the end
- Handle the edge case where `a == b` (same pointer)
