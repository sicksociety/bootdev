#include <stdbool.h>
#include <stdlib.h>

#include "bootlib.h"
#include "munit.h"
#include "snekobject.h"

munit_case(RUN, test_string_copied, {
    char *input = "Hello, World!";
    snek_object_t *obj = new_snek_string(input);

    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, STRING, "kind should be STRING");

    // Should not have pointers be the same - we need to copy the value
    assert_ptr_not_equal(obj->data.v_string, input, "Must copy the string");

    // But should have the same content
    assert_string_equal(obj->data.v_string, input, "Should copy string correctly");

    // Free the string, then free the object
    boot_free(obj->data.v_string);
    boot_free(obj);
    assert(boot_all_freed());
});

munit_case(RUN, test_empty_string, {
    char *input = "";
    snek_object_t *obj = new_snek_string(input);

    assert_not_null(obj, "Should allocate object");
    assert_int(obj->kind, ==, STRING, "kind should be STRING");
    assert_string_equal(obj->data.v_string, "", "Should handle empty string");

    boot_free(obj->data.v_string);
    boot_free(obj);
    assert(boot_all_freed());
});

munit_case(RUN, test_allocates_memory, {
    char *input = "Hello, World!";
    snek_object_t *obj = new_snek_string(input);

    // Should allocate memory for the string with null terminator
    // Object size + string length + 1 for null terminator
    bool is_32_bit = sizeof(void *) == 4;
    int expected = 14 + (is_32_bit ? 8 : 16);  // string + object
    assert_int(boot_alloc_size(), ==, expected, "Must allocate memory for string");

    boot_free(obj->data.v_string);
    boot_free(obj);
    assert(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/copies_value", test_string_copied),
        munit_test("/empty_string", test_empty_string),
        munit_test("/allocates_memory", test_allocates_memory),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("snek-string", tests);

    return munit_suite_main(&suite, NULL, 0, NULL);
}
