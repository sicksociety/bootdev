#pragma once

#include <stdlib.h>

// Allocates an int on the heap and sets the pointer to point to it
// pointer_pointer: address of the pointer to modify
// value: the value to store in the allocated memory
void allocate_int(int** pointer_pointer, int value);
