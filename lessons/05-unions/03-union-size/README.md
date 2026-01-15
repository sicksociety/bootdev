# Lesson 05-03: Union Size

## Learning Objective

Understand how the size of a union is determined by its largest member.

## Concept Explanation

A union's size equals the size of its **largest member**, because all members share the same memory:

```c
union Example {
    char c;      // 1 byte
    int i;       // 4 bytes
    double d;    // 8 bytes
};
// sizeof(union Example) == 8 (size of largest member)
```

### Comparing Struct vs Union Size

```c
struct StructExample {
    char c;      // 1 byte + 3 padding
    int i;       // 4 bytes
    double d;    // 8 bytes
};
// sizeof(struct StructExample) == 16 (sum with alignment)

union UnionExample {
    char c;
    int i;
    double d;
};
// sizeof(union UnionExample) == 8 (largest member only)
```

### Nested Structures in Unions

```c
union Item {
    struct {
        int damage;   // 4 bytes
        int range;    // 4 bytes
    } weapon;         // 8 bytes total
    
    struct {
        int healing;  // 4 bytes
    } potion;         // 4 bytes total
};
// sizeof(union Item) == 8 (weapon is larger)
```

## Your Task

1. Open `sizes.c`
2. Implement functions that return the size of each union
3. Think about which member determines each union's size

## Files to Modify

- `sizes.c` - Implement the size functions

## Expected Behavior

- `get_sensor_size()` returns 8 (long int is 8 bytes on 64-bit)
- `get_item_size()` returns 12 (weapon struct: 3 ints = 12 bytes)
- `get_packet_size()` returns 1032 (ImageData struct is largest)

## Hints

- `sizeof(long int)` is typically 8 bytes on 64-bit systems
- For nested structs, calculate the total size of all members
- The ImageData struct has: 2 ints (8 bytes) + 1024 char array = 1032 bytes
