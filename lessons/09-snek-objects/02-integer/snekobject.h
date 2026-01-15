#ifndef SNEKOBJECT_H
#define SNEKOBJECT_H

typedef enum SnekObjectKind {
    INTEGER,
} snek_object_kind_t;

typedef union SnekObjectData {
    int v_int;
} snek_object_data_t;

typedef struct SnekObject {
    snek_object_kind_t kind;
    snek_object_data_t data;
} snek_object_t;

// Constructor function for integer objects
snek_object_t *new_snek_integer(int value);

#endif // SNEKOBJECT_H
