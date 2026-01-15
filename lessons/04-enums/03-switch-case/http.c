#include <stddef.h>
#include "http.h"

// TODO: Implement http_to_str using a switch statement
// 
// Return the appropriate string for each HTTP error code:
// - HTTP_BAD_REQUEST -> "400 Bad Request"
// - HTTP_UNAUTHORIZED -> "401 Unauthorized"
// - HTTP_NOT_FOUND -> "404 Not Found"
// - HTTP_TEAPOT -> "418 I AM A TEAPOT!"
// - HTTP_INTERNAL_SERVER_ERROR -> "500 Internal Server Error"
// - default -> "Unknown HTTP status code"
//
// Example switch syntax:
// switch (code) {
//     case HTTP_BAD_REQUEST:
//         return "400 Bad Request";
//     // ... more cases
//     default:
//         return "Unknown";
// }

char* http_to_str(http_error_code_t code) {
    // TODO: Implement using a switch statement
    // Return the appropriate string for each HTTP error code:
    // - HTTP_BAD_REQUEST -> "400 Bad Request"
    // - HTTP_UNAUTHORIZED -> "401 Unauthorized"
    // - HTTP_NOT_FOUND -> "404 Not Found"
    // - HTTP_TEAPOT -> "418 I AM A TEAPOT!"
    // - HTTP_INTERNAL_SERVER_ERROR -> "500 Internal Server Error"
    // - default -> "Unknown HTTP status code"
    return NULL;
}
