#pragma once

#include <stdint.h>

// Returns 1 if the system is little-endian, 0 if big-endian
int is_little_endian(void);

// Gets a specific byte from a 32-bit value
// byte_index 0 = lowest address byte
// On little-endian: byte 0 is least significant
// On big-endian: byte 0 is most significant
uint8_t get_byte(uint32_t value, int byte_index);

// Returns the bytes of 0xA1B2C3D4 in memory order (4 bytes)
void get_memory_order(uint8_t* out);
