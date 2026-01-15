# Lesson 04-04: Sizeof Enum

## Learning Objective

Understand how the compiler determines the size of an enum based on its values.

## Concept Explanation

The `sizeof` operator tells you how many bytes a type uses in memory. For enums, the size depends on the range of values:

```c
#include <stdio.h>

enum SmallEnum {
    A, B, C  // Values 0, 1, 2
};

enum BigEnum {
    X = 1000000000,  // 1 billion
    Y, Z
};

printf("SmallEnum: %zu bytes\n", sizeof(enum SmallEnum));  // Usually 4
printf("BigEnum: %zu bytes\n", sizeof(enum BigEnum));      // Usually 4 or 8
```

### How Size is Determined

1. **Minimum size**: Usually `int` (4 bytes on most systems)
2. **Larger values**: If values exceed `int` range, compiler uses larger type
3. **Compiler-dependent**: Different compilers may choose different sizes

### The `sizeof` Operator

```c
sizeof(type)      // Size of a type
sizeof(variable)  // Size of a variable
sizeof expression // Size of expression's result type
```

### Why This Matters

- Memory optimization in embedded systems
- Understanding data alignment
- Interfacing with binary protocols

## Your Task

1. Open `sizes.h`
2. Define two enums:
   - `HttpErrorCode` with HTTP status codes (400, 401, 404, 418, 500)
   - `BigNumbers` with a very large value (123412341234)
3. Open `sizes.c` and implement `get_http_size()` and `get_big_size()`

## Files to Modify

- `sizes.h` - Define the enums
- `sizes.c` - Implement the size functions

## Expected Behavior

- `get_http_size()` returns `sizeof(HttpErrorCode)` (typically 4)
- `get_big_size()` returns `sizeof(BigNumbers)` (typically 8 due to large value)

## Hints

- Use `sizeof(EnumName)` to get the size
- The large number 123412341234 exceeds 32-bit int range
- On 64-bit systems, BigNumbers will likely be 8 bytes
