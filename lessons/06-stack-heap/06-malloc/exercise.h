#pragma once

// Allocates an array of integers on the heap
// Each element is set to: index * multiplier
// Returns NULL if allocation fails or size is too large
//
// Parameters:
//   size - Number of integers to allocate
//   multiplier - Value to multiply each index by
//
// Returns: Heap-allocated array, or NULL on failure
// Caller must free the returned memory!
int* allocate_scalar_array(int size, int multiplier);
