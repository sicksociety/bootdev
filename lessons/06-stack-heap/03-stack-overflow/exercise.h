#pragma once

// Creates a stack-allocated pool and returns its size
// Also copies the initial string into the provided buffer
int create_pool(char* out_initial, int out_size);

// Returns the maximum safe stack allocation size in bytes
int get_safe_stack_size(void);
