#ifndef EXERCISE_H
#define EXERCISE_H

#include <stddef.h>

typedef struct Token {
    char* literal;
    int line;
    int column;
} token_t;

// TODO: Implement this function
// Creates an array of pointers to token_t structs
// Each pointer should point to a newly allocated token_t
// with data copied from the input tokens array
token_t** create_token_pointer_array(token_t* tokens, size_t count);

#endif
