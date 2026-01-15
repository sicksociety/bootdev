# Lesson 05-04: Helper Fields (Tagged Unions)

## Learning Objective

Learn how to use unions with helper fields to access the same data in different ways.

## Concept Explanation

A powerful union pattern is combining structured access with raw byte access:

```c
typedef union {
    struct {
        uint16_t port;
        uint32_t address;
    } fields;
    uint8_t raw[6];  // Same data as raw bytes
} NetworkData;
```

This lets you:
1. Access data with meaningful names (`data.fields.port`)
2. Access raw bytes for serialization (`data.raw[0]`)

### Packet Header Example

```c
typedef union PacketHeader {
    struct {
        uint16_t src_port;   // 2 bytes
        uint16_t dest_port;  // 2 bytes
        uint32_t seq_num;    // 4 bytes
    } tcp_header;            // 8 bytes total
    uint8_t raw[8];          // Same 8 bytes as array
} packet_header_t;
```

### Little Endian Byte Order

On x86/x64 systems (little endian), multi-byte values are stored with the least significant byte first:

```c
uint16_t port = 0x1234;
// In memory: [0x34, 0x12]  (low byte first)

uint32_t seq = 0x9ABCDEF0;
// In memory: [0xF0, 0xDE, 0xBC, 0x9A]
```

## Your Task

1. Open `exercise.h`
2. Define the `packet_header_t` union with:
   - A `tcp_header` struct containing `src_port`, `dest_port`, `seq_num`
   - A `raw[8]` byte array

## Files to Modify

- `exercise.h` - Define the packet_header_t union

## Expected Behavior

- `sizeof(packet_header_t)` should be 8 bytes
- Setting `tcp_header.src_port = 0x1234` should make `raw[0] = 0x34, raw[1] = 0x12`

## Hints

- Use `uint16_t` for ports (2 bytes each)
- Use `uint32_t` for sequence number (4 bytes)
- Use `uint8_t raw[8]` for the byte array
- Include `<stdint.h>` for fixed-width types
