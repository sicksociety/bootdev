# Lesson 06-02: Why a Stack?

## Learning Objective

Understand why the stack is efficient and when to use stack vs heap memory.

## Concept Explanation

### Stack Advantages

1. **Speed**: Stack allocation is just moving a pointer
2. **Automatic cleanup**: Memory freed when function returns
3. **Cache friendly**: Stack memory is contiguous
4. **No fragmentation**: LIFO order prevents gaps

### Stack vs Heap Performance

```c
// Stack allocation - FAST (just move stack pointer)
void fast_function() {
    int array[100];  // Instant allocation
}

// Heap allocation - SLOWER (find free block, bookkeeping)
void slow_function() {
    int* array = malloc(100 * sizeof(int));  // More work
    free(array);  // Must remember to free!
}
```

### When to Use Stack

✅ Use stack for:
- Small, fixed-size data
- Data that only lives during function execution
- Performance-critical code

### When to Use Heap

✅ Use heap for:
- Large data structures
- Data that outlives the function
- Dynamic-sized data (size unknown at compile time)

### Stack Limitations

- Limited size (typically 1-8 MB)
- Can't return pointers to local variables
- Size must be known at compile time

## Your Task

1. Open `exercise.c`
2. Implement `stack_sum()` using stack-allocated array
3. Implement `get_stack_vs_heap_answer()` returning the correct answer

## Files to Modify

- `exercise.c` - Implement the functions

## Expected Behavior

- `stack_sum(5)` returns 0+1+2+3+4 = 10
- `get_stack_vs_heap_answer()` returns "stack" (more performant)

## Hints

- Declare arrays on the stack: `int arr[size];` (VLA - Variable Length Array)
- Stack allocation is faster because it's just pointer arithmetic
