#pragma once

#include <stddef.h>

// TODO: Define an enum called 'HttpErrorCode' with these values:
// - HTTP_BAD_REQUEST = 400
// - HTTP_UNAUTHORIZED = 401
// - HTTP_NOT_FOUND = 404
// - HTTP_I_AM_A_TEAPOT = 418
// - HTTP_INTERNAL_SERVER_ERROR = 500

typedef enum {
    HTTP_BAD_REQUEST = 400,
    HTTP_UNAUTHORIZED = 401,
    HTTP_NOT_FOUND = 404,
    HTTP_I_AM_A_TEAPOT = 418,
    HTTP_INTERNAL_SERVER_ERROR = 500
} HttpErrorCode;

// TODO: Define an enum called 'BigNumbers' with:
// - BIG = 123412341234 (a very large number!)
// - BIGGER (auto-increments)
// - BIGGEST (auto-increments)

typedef enum {
    BIG = 123412341234,
    BIGGER,
    BIGGEST
} BigNumbers;

// Returns the size of HttpErrorCode enum in bytes
size_t get_http_size(void);

// Returns the size of BigNumbers enum in bytes
size_t get_big_size(void);
