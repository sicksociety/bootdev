# Reference Counting

## Learning Objective

Understand reference counting as a garbage collection strategy and add a refcount field to snek objects.

## Concept Explanation

**Reference counting** is one of the simplest garbage collection strategies. The idea is:

1. Each object tracks how many references point to it
2. When a new reference is created, increment the count
3. When a reference is removed, decrement the count
4. When the count reaches zero, free the object

```c
typedef struct Object {
    int data;
    size_t refcount;  // Track number of references
} object_t;

object_t *new_object(int data) {
    object_t *obj = malloc(sizeof(object_t));
    obj->data = data;
    obj->refcount = 1;  // Starts at 1 (the creator has a reference)
    return obj;
}
```

### Why Start at 1?

When you create an object, you immediately have a reference to it (the pointer returned by the constructor). So the initial refcount is 1, not 0.

```c
object_t *obj = new_object(42);  // refcount = 1
// obj is a reference to the object
```

### Advantages of Reference Counting

- Simple to understand and implement
- Deterministic - objects freed immediately when unused
- No "stop the world" pauses

### Disadvantages

- Can't handle circular references (we'll address this later)
- Overhead on every pointer assignment

## Your Task

1. Open `snekobject.h`
2. Add a `refcount` field of type `size_t` to the `snek_object_t` struct
3. Open `snekobject.c`
4. Implement `_new_snek_object()` to initialize refcount to 1
5. Run the tests to verify

## Files to Modify

- `snekobject.h` - Add refcount field to struct
- `snekobject.c` - Initialize refcount in _new_snek_object

## Hints

- The refcount field should be `size_t` type
- Add it after the `data` field in the struct
- Use `boot_calloc` instead of `boot_malloc` to zero-initialize
- Set `obj->refcount = 1` after allocation
