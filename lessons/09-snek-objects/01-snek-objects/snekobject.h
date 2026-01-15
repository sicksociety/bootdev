#ifndef SNEKOBJECT_H
#define SNEKOBJECT_H

// TODO: Define an enum called SnekObjectKind with INTEGER as the first value
// Use typedef to create snek_object_kind_t as an alias
typedef enum SnekObjectKind {
    INTEGER = 0
} snek_object_kind_t;

// TODO: Define a union called SnekObjectData with a field:
//   - int v_int
// Use typedef to create snek_object_data_t as an alias
typedef union SnekObjectData {
    int v_int;
} snek_object_data_t;

// TODO: Define a struct called SnekObject with fields:
//   - snek_object_kind_t kind
//   - snek_object_data_t data
// Use typedef to create snek_object_t as an alias
typedef struct SnekObject {
    snek_object_kind_t kind;
    snek_object_data_t data;
} snek_object_t;

#endif // SNEKOBJECT_H
