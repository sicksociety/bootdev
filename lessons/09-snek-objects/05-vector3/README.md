# Lesson 09-05: Vector3 Objects

## Learning Objective

Implement composite objects that contain references to other snek objects, introducing the concept of object graphs.

## Concept Explanation

A Vector3 represents a 3D point or direction with x, y, z components. Unlike strings where we copy data, vectors store **references** to other snek objects:

```c
typedef struct SnekVector {
    snek_object_t *x;
    snek_object_t *y;
    snek_object_t *z;
} snek_vector_t;
```

### Reference vs Copy

For vectors, we store references (pointers) rather than copies:

```c
// Vector stores references to existing objects
snek_object_t *x = new_snek_float(1.0);
snek_object_t *y = new_snek_float(2.0);
snek_object_t *z = new_snek_float(3.0);
snek_object_t *vec = new_snek_vector3(x, y, z);

// vec->data.v_vector3.x == x (same pointer!)
```

### Why References?

- **Flexibility**: Components can be any snek object type
- **Sharing**: Multiple vectors can reference the same object
- **Memory efficiency**: No copying of potentially large objects

### Forward Declaration

Since `snek_vector_t` contains pointers to `snek_object_t`, and `snek_object_t` contains `snek_vector_t`, we need a forward declaration:

```c
typedef struct SnekObject snek_object_t;  // Forward declaration

typedef struct SnekVector {
    snek_object_t *x;
    snek_object_t *y;
    snek_object_t *z;
} snek_vector_t;
```

## Your Task

Implement `new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z)` that:

1. Returns `NULL` if any of x, y, or z is `NULL`
2. Allocates a new `snek_object_t` using `boot_malloc`
3. Sets `kind` to `VECTOR3`
4. Stores the x, y, z pointers (not copies!) in `data.v_vector3`
5. Returns the pointer to the new object

## Files to Modify

- `snekobject.c` - Implement new_snek_vector3 function

## Hints

- Check for NULL inputs first, before allocating
- Use compound literal syntax: `(snek_vector_t){ .x = x, .y = y, .z = z }`
- The vector does NOT own the component objects - don't free them in the constructor
