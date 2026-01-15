# Lesson 05-02: Union Memory Layout

## Learning Objective

Understand how unions share memory and how accessing different members interprets the same bytes differently.

## Concept Explanation

In a union, all members occupy the **same memory location**. When you write to one member and read from another, you're reinterpreting the same bytes:

```c
union IntOrFloat {
    int i;
    float f;
};

union IntOrFloat u;
u.i = 1065353216;  // Write as int
printf("%f\n", u.f);  // Read as float: prints 1.0!
```

### Memory Sharing Example

```c
typedef union {
    int value;
    unsigned int err;
} val_or_err_t;

val_or_err_t x = { .value = -1 };
// x.value is -1 (signed interpretation)
// x.err is 4294967295 (unsigned interpretation of same bits!)
```

### Why This Matters

1. **Type punning**: Reinterpret bits as different types
2. **Memory efficiency**: Store different types in same space
3. **Understanding binary**: See how negative numbers are stored

### Two's Complement

Negative numbers use two's complement representation:
- `-1` in binary (32-bit): `11111111 11111111 11111111 11111111`
- Same bits as unsigned: `4294967295` (UINT_MAX)

## Your Task

1. Open `layout.c`
2. Create a union `val_or_err_t` with `int value` and `unsigned int err`
3. Implement `get_value_bits()` and `get_err_bits()` to demonstrate memory sharing

## Files to Modify

- `layout.c` - Define the union and implement the functions

## Expected Behavior

- Setting `value = -420` and reading `err` gives a large unsigned number
- Setting `err = UINT_MAX` and reading `value` gives `-1`

## Hints

- Use designated initializers: `{ .value = -420 }`
- `UINT_MAX` is defined in `<limits.h>`
- The same bits look different when interpreted as signed vs unsigned
