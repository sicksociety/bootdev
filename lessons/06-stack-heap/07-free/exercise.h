#pragma once

// Allocates a scalar list on the heap
// Each element is: index * multiplier
int* allocate_scalar_list(int size, int multiplier);

// Allocates and frees many lists to demonstrate proper memory management
// Returns the number of successful allocations
int allocate_and_free_lists(int num_lists, int list_size);
