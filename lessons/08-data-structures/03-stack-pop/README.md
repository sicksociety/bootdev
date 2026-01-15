# Lesson 08-03: Stack Pop

## Learning Objective

Implement the pop operation for a stack (LIFO - Last In, First Out behavior).

## Concept Explanation

The pop operation removes and returns the top element from the stack. This is the core of LIFO (Last In, First Out) behavior.

### The Pop Algorithm

1. Check if the stack is empty (`count == 0`)
2. If empty, return `NULL`
3. Decrement `count`
4. Return the element at the new `count` position

### Why Decrement First?

The `count` field points to the next empty slot, not the last element:

```
Before pop (count=3):
Index:    0       1       2       3
        +-------+-------+-------+-------+
        | ptr_a | ptr_b | ptr_c | empty |
        +-------+-------+-------+-------+
                                  ^
                                count points here

After count-- (count=2):
Index:    0       1       2       3
        +-------+-------+-------+-------+
        | ptr_a | ptr_b | ptr_c | empty |
        +-------+-------+-------+-------+
                          ^
                        count now points to element to return
```

### LIFO Behavior

```c
stack_push(s, &a);  // Stack: [a]
stack_push(s, &b);  // Stack: [a, b]
stack_push(s, &c);  // Stack: [a, b, c]

stack_pop(s);  // Returns &c, Stack: [a, b]
stack_pop(s);  // Returns &b, Stack: [a]
stack_pop(s);  // Returns &a, Stack: []
stack_pop(s);  // Returns NULL (empty)
```

## Your Task

1. Open `snekstack.c`
2. Implement `stack_pop()`:
   - Return `NULL` if stack is empty
   - Decrement `count`
   - Return the element at the new `count` position

## Files to Modify

- `snekstack.c` - Implement the `stack_pop` function (stub provided)

## Expected Behavior

```c
my_stack_t* s = stack_new(2);
int one = 1, two = 2;

stack_push(s, &one);
stack_push(s, &two);

int* popped = stack_pop(s);  // Returns &two
popped = stack_pop(s);       // Returns &one
popped = stack_pop(s);       // Returns NULL
```

## Hints

- Check `stack->count == 0` for empty stack
- Decrement count BEFORE accessing the element
- Return `stack->data[stack->count]` after decrementing
