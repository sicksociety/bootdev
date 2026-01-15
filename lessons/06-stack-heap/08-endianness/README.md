# Lesson 06-08: Endianness

## Learning Objective

Understand big-endian vs little-endian byte ordering and how it affects memory layout.

## Concept Explanation

**Endianness** describes the order in which bytes of a multi-byte value are stored in memory.

### Little-Endian (x86, x64, ARM)

Least significant byte stored at lowest address:

```
Value: 0xA1B2C3D4

Memory (low to high address):
[D4] [C3] [B2] [A1]
 ^--- Least significant byte first
```

### Big-Endian (Network byte order, some older systems)

Most significant byte stored at lowest address:

```
Value: 0xA1B2C3D4

Memory (low to high address):
[A1] [B2] [C3] [D4]
 ^--- Most significant byte first
```

### Visualizing with Code

```c
uint32_t value = 0xA1B2C3D4;
uint8_t* bytes = (uint8_t*)&value;

// On little-endian (most modern systems):
// bytes[0] = 0xD4
// bytes[1] = 0xC3
// bytes[2] = 0xB2
// bytes[3] = 0xA1
```

### Why It Matters

1. **Network protocols** use big-endian (network byte order)
2. **File formats** may specify endianness
3. **Cross-platform code** must handle both

## Your Task

1. Open `exercise.c`
2. Implement `is_little_endian()` to detect system endianness
3. Implement `get_byte()` to extract a specific byte from a 32-bit value

## Files to Modify

- `exercise.c` - Implement the functions

## Expected Behavior

- `is_little_endian()` returns 1 on x86/x64 systems
- `get_byte(0xA1B2C3D4, 0)` returns 0xD4 on little-endian

## Hints

- Use a union or pointer cast to access individual bytes
- On little-endian: byte 0 is the least significant byte
- Most desktop/laptop computers are little-endian
