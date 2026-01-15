#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

#include "bootlib.h"

// Internal allocation tracking structure
typedef struct Allocation {
    void *ptr;
    size_t size;
    bool freed;
    struct Allocation *next;
} Allocation;

// Global tracking state
static Allocation *allocations = NULL;
static int allocated_count = 0;
static int reallocated_count = 0;
static int total_size = 0;

// Internal helper functions
static void *create_allocation(void *allocated, size_t size);
static Allocation *find_allocation(void *ptr);

void *boot_malloc(size_t size) {
    void *allocated = malloc(size);
    if (allocated == NULL) return NULL;
    return create_allocation(allocated, size);
}

void *boot_calloc(size_t num, size_t size) {
    void *allocated = calloc(num, size);
    if (allocated == NULL) return NULL;
    return create_allocation(allocated, num * size);
}

void *boot_realloc(void *ptr, size_t size) {
    if (ptr == NULL) return NULL;

    void *allocated = realloc(ptr, size);
    if (allocated == NULL) return NULL;

    reallocated_count++;

    Allocation *allocation = find_allocation(ptr);
    if (allocation == NULL) {
        // ptr wasn't tracked, create new allocation
        return create_allocation(allocated, size);
    }

    if (allocated == ptr) {
        // realloc resized the existing ptr's memory block
        total_size += size - allocation->size;
        allocation->size = size;
        return allocated;
    }

    // realloc moved to new location
    allocation->freed = true;
    allocated_count--;
    total_size -= allocation->size;

    return create_allocation(allocated, size);
}

void boot_free(void *ptr) {
    if (ptr == NULL) return;

    free(ptr);

    Allocation *allocation = find_allocation(ptr);
    if (allocation != NULL && !allocation->freed) {
        allocation->freed = true;
        allocated_count--;
        total_size -= allocation->size;
    }
}

// -----------------------------------------
// Tracking utilities

bool boot_all_freed(void) {
    return allocated_count == 0;
}

bool boot_is_freed(void *ptr) {
    Allocation *allocation = find_allocation(ptr);
    return allocation != NULL && allocation->freed;
}

int boot_realloc_count(void) {
    return reallocated_count;
}

int boot_alloc_size(void) {
    return total_size;
}

// -----------------------------------------
// Internal helpers

static void *create_allocation(void *allocated, size_t size) {
    if (allocated == NULL) return NULL;

    total_size += size;

    Allocation *allocation = (Allocation *)malloc(sizeof(Allocation));
    if (allocation == NULL) return NULL;

    allocation->ptr = allocated;
    allocation->size = size;
    allocation->freed = false;
    allocation->next = allocations;
    allocations = allocation;

    allocated_count++;

    return allocated;
}

static Allocation *find_allocation(void *ptr) {
    if (allocations == NULL) return NULL;

    Allocation *current = allocations;
    while (current != NULL) {
        if (current->ptr == ptr) return current;
        current = current->next;
    }

    return NULL;
}
