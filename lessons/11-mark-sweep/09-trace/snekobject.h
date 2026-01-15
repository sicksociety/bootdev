#ifndef SNEKOBJECT_H
#define SNEKOBJECT_H

#include <stdbool.h>
#include <stddef.h>

#include "stack.h"

typedef struct SnekObject snek_object_t;

void snek_object_free(snek_object_t *obj);

typedef enum SnekObjectKind {
    INTEGER,
    FLOAT,
    STRING,
    VECTOR3,
    ARRAY,
} snek_object_kind_t;

typedef struct SnekVector {
    snek_object_t *x;
    snek_object_t *y;
    snek_object_t *z;
} snek_vector_t;

typedef struct SnekArray {
    size_t size;
    snek_object_t **elements;
} snek_array_t;

typedef union SnekObjectData {
    int v_int;
    float v_float;
    char *v_string;
    snek_vector_t v_vector3;
    snek_array_t v_array;
} snek_object_data_t;

typedef struct SnekObject {
    bool is_marked;

    snek_object_kind_t kind;
    snek_object_data_t data;
} snek_object_t;

bool snek_array_set(snek_object_t *array, size_t index, snek_object_t *value);
snek_object_t *snek_array_get(snek_object_t *array, size_t index);

#endif // SNEKOBJECT_H
