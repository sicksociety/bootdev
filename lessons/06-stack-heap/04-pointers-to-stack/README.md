# Lesson 06-04: Pointers to the Stack

## Learning Objective

Understand the dangers of returning pointers to stack-allocated memory.

## Concept Explanation

### The Danger: Dangling Pointers

When a function returns, its stack frame is destroyed. Any pointer to that memory becomes **dangling** (invalid):

```c
// DANGEROUS - DON'T DO THIS!
int* bad_function() {
    int x = 42;
    return &x;  // x is destroyed when function returns!
}

int main() {
    int* ptr = bad_function();
    printf("%d\n", *ptr);  // UNDEFINED BEHAVIOR!
}
```

### Safe Alternatives

**Option 1: Return by value (copy)**
```c
coord_t new_coord(int x, int y) {
    coord_t c;
    c.x = x;
    c.y = y;
    return c;  // Returns a COPY - safe!
}
```

**Option 2: Use output parameters**
```c
void init_coord(coord_t* out, int x, int y) {
    out->x = x;
    out->y = y;
}
```

**Option 3: Allocate on heap**
```c
coord_t* new_coord_heap(int x, int y) {
    coord_t* c = malloc(sizeof(coord_t));
    c->x = x;
    c->y = y;
    return c;  // Heap memory persists - safe!
}
```

## Your Task

1. Open `exercise.c`
2. Implement `new_coord()` that returns a coord_t by value
3. This is safe because the struct is copied on return

## Files to Modify

- `exercise.c` - Implement the new_coord function

## Expected Behavior

- `new_coord(10, 20)` returns a coord_t with x=10, y=20
- The returned struct is a copy, so it's safe to use

## Hints

- Return the struct by value, not a pointer
- Create a local coord_t, set its fields, and return it
- The compiler copies the struct to the caller's stack frame
