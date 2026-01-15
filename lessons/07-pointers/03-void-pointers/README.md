# Lesson 07-03: Void Pointers

## Learning Objective

Understand void pointers as generic pointers that can point to any type, and learn how to safely cast them.

## Concept Explanation

A `void*` is a generic pointer that can point to any data type. It's the C way of achieving type-agnostic code.

### What is a Void Pointer?

```c
void* ptr;  // Can point to anything

int x = 42;
float y = 3.14;

ptr = &x;  // Valid - points to int
ptr = &y;  // Valid - points to float
```

### The Catch: No Direct Dereferencing

You cannot dereference a `void*` directly because the compiler doesn't know the size:

```c
void* ptr = &x;
// *ptr = 10;  // ERROR! Can't dereference void*
```

### Casting to Use

You must cast to the correct type before dereferencing:

```c
void* ptr = &x;
int* int_ptr = (int*)ptr;  // Cast to int*
*int_ptr = 10;             // Now we can dereference
```

### Common Use Case: Type-Agnostic Functions

```c
void zero_out(void* ptr, enum Type type) {
    if (type == INT) {
        *(int*)ptr = 0;
    } else if (type == FLOAT) {
        *(float*)ptr = 0.0f;
    }
}
```

### Why Use Void Pointers?

1. Generic data structures (like our stack)
2. Callback functions
3. Memory allocation (`malloc` returns `void*`)
4. Interfacing with libraries

## Your Task

1. Open `exercise.h` and examine the snek object types
2. Open `exercise.c` and implement `snek_zero_out()`
   - Takes a `void*` pointer and a `snek_object_kind_t` enum
   - Cast the pointer to the appropriate type based on the kind
   - Set the `value` field to zero

## Files to Modify

- `exercise.c` - Implement the function (stub provided)

## Expected Behavior

```c
snek_int_t integer = {"x", 42};
snek_zero_out(&integer, INTEGER);
// integer.value is now 0

snek_float_t flt = {"pi", 3.14};
snek_zero_out(&flt, FLOAT);
// flt.value is now 0.0
```

## Hints

- Use `if` statements to check the `kind` parameter
- Cast the `void*` to the appropriate struct pointer type
- Access the `value` field through the casted pointer
- Example: `((snek_int_t*)ptr)->value = 0;`
