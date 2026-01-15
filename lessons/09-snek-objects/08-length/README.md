# Lesson 09-08: Snek Length

## Learning Objective

Implement a polymorphic length function that returns the "length" of any snek object based on its type.

## Concept Explanation

In Python, `len()` works on many types - strings, lists, tuples, etc. We'll implement similar behavior:

```c
int snek_length(snek_object_t *obj);
```

### Length by Type

| Type | Length |
|------|--------|
| INTEGER | 1 |
| FLOAT | 1 |
| STRING | strlen(value) |
| VECTOR3 | 3 |
| ARRAY | size |
| NULL | -1 (error) |

### Polymorphism in C

Since C doesn't have method dispatch, we use a switch on the type tag:

```c
int snek_length(snek_object_t *obj) {
    if (obj == NULL) return -1;
    
    switch (obj->kind) {
        case INTEGER: return 1;
        case FLOAT: return 1;
        case STRING: return strlen(obj->data.v_string);
        case VECTOR3: return 3;
        case ARRAY: return obj->data.v_array.size;
        default: return -1;
    }
}
```

### Why Return -1 for Errors?

- Length is always non-negative for valid objects
- -1 clearly indicates an error condition
- Caller can check: `if (snek_length(obj) < 0) { /* handle error */ }`

## Your Task

Implement `snek_length(snek_object_t *obj)` that:

1. Returns -1 if obj is NULL
2. Returns 1 for INTEGER and FLOAT
3. Returns `strlen(obj->data.v_string)` for STRING
4. Returns 3 for VECTOR3
5. Returns `obj->data.v_array.size` for ARRAY
6. Returns -1 for unknown types

## Files to Modify

- `snekobject.c` - Implement snek_length function

## Hints

- Use a switch statement on `obj->kind`
- Remember to include `<string.h>` for strlen
- Cast array size to int if needed (size_t is unsigned)
