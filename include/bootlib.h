#pragma once

#include <stdbool.h>
#include <stddef.h>

// Memory allocation wrappers that track allocations for leak detection
void *boot_malloc(size_t size);
void *boot_calloc(size_t num, size_t size);
void *boot_realloc(void *ptr, size_t size);
void boot_free(void *ptr);

// Memory tracking utilities
bool boot_all_freed(void);      // Returns true if all allocations have been freed
bool boot_is_freed(void *ptr);  // Check if a specific pointer has been freed
int boot_realloc_count(void);   // Number of realloc calls made
int boot_alloc_size(void);      // Total bytes currently allocated
