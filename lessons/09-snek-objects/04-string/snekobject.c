#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "bootlib.h"
#include "snekobject.h"

// TODO: Implement new_snek_string
// 1. Allocate memory for a snek_object_t using boot_malloc
// 2. If allocation fails, return NULL
// 3. Calculate string length using strlen()
// 4. Allocate memory for the string copy (length + 1 for null terminator)
// 5. If string allocation fails, free the object and return NULL
// 6. Copy the string using strcpy()
// 7. Set kind to STRING
// 8. Set data.v_string to point to the copied string
// 9. Return the pointer to the new object

snek_object_t *new_snek_string(char *value) {
    // TODO: Implement this function
    // 1. Allocate memory for a snek_object_t using boot_malloc
    // 2. If allocation fails, return NULL
    // 3. Calculate string length using strlen()
    // 4. Allocate memory for the string copy (length + 1 for null terminator)
    // 5. If string allocation fails, free the object and return NULL
    // 6. Copy the string using strcpy()
    // 7. Set kind to STRING
    // 8. Set data.v_string to point to the copied string
    // 9. Return the pointer to the new object
    return NULL;
}

// don't touch below this line

snek_object_t *new_snek_integer(int value) {
    snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    obj->kind = INTEGER;
    obj->data.v_int = value;
    return obj;
}

snek_object_t *new_snek_float(float value) {
    snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    obj->kind = FLOAT;
    obj->data.v_float = value;
    return obj;
}
