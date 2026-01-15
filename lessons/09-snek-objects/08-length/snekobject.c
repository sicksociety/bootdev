#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "bootlib.h"
#include "snekobject.h"

// TODO: Implement snek_length
// 1. Return -1 if obj is NULL
// 2. For INTEGER: return 1
// 3. For FLOAT: return 1
// 4. For STRING: return strlen(obj->data.v_string)
// 5. For VECTOR3: return 3
// 6. For ARRAY: return obj->data.v_array.size (cast to int)
// 7. For unknown types: return -1

int snek_length(snek_object_t *obj) {
    // TODO: Implement this function
    // 1. Return -1 if obj is NULL
    // 2. For INTEGER: return 1
    // 3. For FLOAT: return 1
    // 4. For STRING: return strlen(obj->data.v_string)
    // 5. For VECTOR3: return 3
    // 6. For ARRAY: return obj->data.v_array.size (cast to int)
    // 7. For unknown types: return -1
    return -1;
}

// don't touch below this line

bool snek_array_set(snek_object_t *array, size_t index, snek_object_t *value) {
    if (array == NULL || value == NULL) return false;
    if (array->kind != ARRAY) return false;
    if (index >= array->data.v_array.size) return false;

    array->data.v_array.elements[index] = value;
    return true;
}

snek_object_t *snek_array_get(snek_object_t *array, size_t index) {
    if (array == NULL) return NULL;
    if (array->kind != ARRAY) return NULL;
    if (index >= array->data.v_array.size) return NULL;

    return array->data.v_array.elements[index];
}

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
