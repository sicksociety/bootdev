#include "../../include/munit.h"
#include "exercise.h"

munit_case(RUN, test_is_little_endian, {
    int result = is_little_endian();
    // Most modern systems (x86, x64, ARM) are little-endian
    assert_int(result, ==, 1, "System should be little-endian");
});

munit_case(RUN, test_get_byte_little_endian, {
    // On little-endian, 0xA1B2C3D4 is stored as [D4, C3, B2, A1]
    uint32_t value = 0xA1B2C3D4;
    
    if (is_little_endian()) {
        munit_assert_uint8(get_byte(value, 0), ==, 0xD4, "Byte 0 should be 0xD4");
        munit_assert_uint8(get_byte(value, 1), ==, 0xC3, "Byte 1 should be 0xC3");
        munit_assert_uint8(get_byte(value, 2), ==, 0xB2, "Byte 2 should be 0xB2");
        munit_assert_uint8(get_byte(value, 3), ==, 0xA1, "Byte 3 should be 0xA1");
    }
});

munit_case(RUN, test_memory_order, {
    uint8_t bytes[4];
    get_memory_order(bytes);
    
    if (is_little_endian()) {
        // Little-endian: LSB first
        munit_assert_uint8(bytes[0], ==, 0xD4, "bytes[0] should be 0xD4");
        munit_assert_uint8(bytes[1], ==, 0xC3, "bytes[1] should be 0xC3");
        munit_assert_uint8(bytes[2], ==, 0xB2, "bytes[2] should be 0xB2");
        munit_assert_uint8(bytes[3], ==, 0xA1, "bytes[3] should be 0xA1");
    }
});

int main() {
    MunitTest tests[] = {
        munit_test("/is_little_endian", test_is_little_endian),
        munit_test("/get_byte", test_get_byte_little_endian),
        munit_test("/memory_order", test_memory_order),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("endianness", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
