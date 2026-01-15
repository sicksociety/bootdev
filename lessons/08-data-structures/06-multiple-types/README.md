# Lesson 08-06: Multiple Types

## Learning Objective

Use void pointers to store different types (floats, strings, etc.) in the same stack.

## Concept Explanation

Since our stack stores `void*` pointers, we can store pointers to any type. This allows us to create heterogeneous collections - stacks that hold different types of data.

### Storing Different Types

```c
// Store a float
float* pi = malloc(sizeof(float));
*pi = 3.14;
stack_push(s, pi);

// Store a string
char* str = malloc(strlen("hello") + 1);
strcpy(str, "hello");
stack_push(s, str);

// Store an int
int* num = malloc(sizeof(int));
*num = 42;
stack_push(s, num);
```

### The Challenge: Type Information

The stack doesn't know what type each element is. You must:
1. Remember what type each element is
2. Cast correctly when retrieving

```c
// Retrieving - you must know the types!
float* f = (float*)stack_pop(s);  // Must know this is a float*
char* s = (char*)stack_pop(s);    // Must know this is a char*
```

### Memory Management

When storing heap-allocated data:
1. Allocate memory for each item
2. Copy the data into the allocated memory
3. Push the pointer onto the stack
4. When done, free each item before freeing the stack

### String Allocation

For strings, remember to allocate enough space for the null terminator:

```c
const char* text = "Hello";
char* str = malloc(strlen(text) + 1);  // +1 for '\0'
strcpy(str, text);
```

## Your Task

1. Open `exercise.c`
2. Implement `stack_push_multiple_types()`:
   - Allocate a float, set it to 3.14, push it
   - Allocate a string "Sneklang is blazingly slow!", push it

## Files to Modify

- `exercise.c` - Implement the function (stub provided)

## Expected Behavior

```c
my_stack_t* s = stack_new(4);
stack_push_multiple_types(s);

float* f = s->data[0];   // *f == 3.14
char* str = s->data[1];  // str == "Sneklang is blazingly slow!"
```

## Hints

- Use `malloc(sizeof(float))` for the float
- Use `malloc(strlen(text) + 1)` for the string (include null terminator)
- Use `strcpy()` to copy the string
- Check malloc return values for NULL
