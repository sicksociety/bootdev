#include "exercise.h"

int is_little_endian(void) {
    // TODO: Implement this function
    // 1. Create a uint16_t with value 1
    // 2. Cast its address to uint8_t*
    // 3. Check if first byte is 1 (little endian) or 0 (big endian)
    return 0;
}

uint8_t get_byte(uint32_t value, int byte_index) {
    // TODO: Implement this function
    // 1. Cast &value to uint8_t*
    // 2. Return bytes[byte_index]
    return 0;
}

void get_memory_order(uint8_t* out) {
    // TODO: Implement this function
    // 1. Create uint32_t value = 0xA1B2C3D4
    // 2. Cast to uint8_t* and copy 4 bytes to out array
}
