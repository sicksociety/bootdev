# Lesson 08-04: Stack Free

## Learning Objective

Implement proper cleanup for the stack to prevent memory leaks.

## Concept Explanation

When we're done with a stack, we need to free all the memory we allocated. This includes both the data array and the stack struct itself.

### Memory to Free

When we create a stack, we allocate:
1. The `my_stack_t` struct itself
2. The `data` array (array of void pointers)

Both must be freed to avoid memory leaks.

### The Free Algorithm

1. Check if stack is NULL (safety check)
2. Free the data array if it exists
3. Free the stack struct

```c
void stack_free(my_stack_t* stack) {
    if (stack == NULL) return;
    
    if (stack->data != NULL) {
        boot_free(stack->data);
        stack->data = NULL;  // Good practice
    }
    
    boot_free(stack);
}
```

### Order Matters!

You must free the inner allocation (data) before the outer allocation (stack):

```c
// CORRECT:
boot_free(stack->data);  // Free inner first
boot_free(stack);        // Then free outer

// WRONG - Use after free!
boot_free(stack);        // Stack is freed
boot_free(stack->data);  // Accessing freed memory!
```

### Memory Leak Detection

Using `boot_all_freed()` helps verify all memory was properly freed:

```c
my_stack_t* s = stack_new(10);
// ... use the stack ...
stack_free(s);
assert(boot_all_freed());  // Should pass!
```

## Your Task

1. Open `snekstack.c`
2. Implement `stack_free()`:
   - Handle NULL stack pointer
   - Free the data array
   - Free the stack struct

## Files to Modify

- `snekstack.c` - Implement the `stack_free` function (stub provided)

## Expected Behavior

```c
my_stack_t* s = stack_new(10);
stack_push(s, &value);
stack_free(s);
assert(boot_all_freed());  // All memory freed!
```

## Hints

- Always check for NULL before freeing
- Free `stack->data` before `stack`
- Setting pointers to NULL after freeing is good practice
- Use `boot_free()` instead of `free()` for memory tracking
