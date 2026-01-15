#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "bootlib.h"
#include "snekobject.h"

// TODO: Implement snek_array_set
// 1. Return false if array or value is NULL
// 2. Return false if array->kind is not ARRAY
// 3. Return false if index >= array->data.v_array.size
// 4. Set array->data.v_array.elements[index] = value
// 5. Return true

bool snek_array_set(snek_object_t *array, size_t index, snek_object_t *value) {
    // TODO: Implement this function
    // 1. Return false if array or value is NULL
    // 2. Return false if array->kind is not ARRAY
    // 3. Return false if index >= array->data.v_array.size
    // 4. Set array->data.v_array.elements[index] = value
    // 5. Return true
    return false;
}

// TODO: Implement snek_array_get
// 1. Return NULL if array is NULL
// 2. Return NULL if array->kind is not ARRAY
// 3. Return NULL if index >= array->data.v_array.size
// 4. Return array->data.v_array.elements[index]

snek_object_t *snek_array_get(snek_object_t *array, size_t index) {
    // TODO: Implement this function
    // 1. Return NULL if array is NULL
    // 2. Return NULL if array->kind is not ARRAY
    // 3. Return NULL if index >= array->data.v_array.size
    // 4. Return array->data.v_array.elements[index]
    return NULL;
}

// don't touch below this line

snek_object_t *new_snek_array(size_t size) {
    snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    snek_object_t **elements = boot_calloc(size, sizeof(snek_object_t *));
    if (elements == NULL) {
        boot_free(obj);
        return NULL;
    }

    obj->kind = ARRAY;
    obj->data.v_array = (snek_array_t){ .size = size, .elements = elements };
    return obj;
}

snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z) {
    if (x == NULL || y == NULL || z == NULL) return NULL;

    snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    obj->kind = VECTOR3;
    obj->data.v_vector3 = (snek_vector_t){ .x = x, .y = y, .z = z };
    return obj;
}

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

snek_object_t *new_snek_string(char *value) {
    snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    size_t len = strlen(value);
    char *dst = boot_malloc(len + 1);
    if (dst == NULL) {
        boot_free(obj);
        return NULL;
    }

    strcpy(dst, value);
    obj->kind = STRING;
    obj->data.v_string = dst;
    return obj;
}
