# Lesson 08-02: Stack Push

## Learning Objective

Implement the push operation for a stack data structure with automatic capacity doubling.

## Concept Explanation

The push operation adds an element to the top of the stack. When the stack is full, we need to grow it by reallocating memory.

### The Push Algorithm

1. Check if the stack is full (`count >= capacity`)
2. If full, double the capacity using `realloc`
3. Add the element at position `count`
4. Increment `count`

### Growing the Stack

When the stack is full, we use `realloc` to double its capacity:

```c
if (stack->count >= stack->capacity) {
    void** new_data = boot_realloc(stack->data, sizeof(void*) * stack->capacity * 2);
    if (new_data == NULL) return;  // Allocation failed
    stack->data = new_data;
    stack->capacity *= 2;
}
```

### Why Double?

Doubling the capacity gives us amortized O(1) push operations. If we only added one slot at a time, we'd have O(n) performance due to frequent reallocations.

### Memory Layout After Push

```
Before push (count=2, capacity=2):
+-------+-------+
| ptr_a | ptr_b |
+-------+-------+

After push with resize (count=3, capacity=4):
+-------+-------+-------+-------+
| ptr_a | ptr_b | ptr_c | empty |
+-------+-------+-------+-------+
```

## Your Task

1. Open `snekstack.c`
2. Implement `stack_push()`:
   - If stack is full, double capacity using `boot_realloc`
   - Add the element at `stack->data[stack->count]`
   - Increment `stack->count`

## Files to Modify

- `snekstack.c` - Implement the `stack_push` function (stub provided)

## Expected Behavior

```c
my_stack_t* s = stack_new(2);
int a = 1, b = 2, c = 3;

stack_push(s, &a);  // count=1, capacity=2
stack_push(s, &b);  // count=2, capacity=2
stack_push(s, &c);  // count=3, capacity=4 (doubled!)
```

## Hints

- Use `boot_realloc(stack->data, sizeof(void*) * stack->capacity * 2)`
- Check if realloc returns NULL (allocation failure)
- Update both `stack->data` and `stack->capacity` after successful realloc
- The element goes at index `stack->count` before incrementing
