#include <stdlib.h>

#include "bootlib.h"
#include "snekobject.h"

// TODO: Implement new_snek_float
// 1. Allocate memory for a snek_object_t using boot_malloc
// 2. If allocation fails (NULL), return NULL
// 3. Set the kind field to FLOAT
// 4. Set data.v_float to the provided value
// 5. Return the pointer to the new object

snek_object_t *new_snek_float(float value) {
    // TODO: Implement this function
    // 1. Allocate memory for a snek_object_t using boot_malloc
    // 2. If allocation fails (NULL), return NULL
    // 3. Set the kind field to FLOAT
    // 4. Set data.v_float to the provided value
    // 5. Return the pointer to the new object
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
