#include "../../include/munit.h"
#include "sizes.h"

munit_case(RUN, test_http_size, {
    size_t http_size = get_http_size();
    // HTTP codes fit in 4 bytes (int)
    assert_true(http_size >= 4);
    assert_true(http_size <= 8);
});

munit_case(RUN, test_big_size, {
    size_t big_size = get_big_size();
    // 123412341234 requires more than 32 bits, so at least 8 bytes
    assert_true(big_size >= 8);
});

munit_case(RUN, test_big_larger_than_http, {
    size_t http_size = get_http_size();
    size_t big_size = get_big_size();
    // BigNumbers should be larger or equal (due to large value)
    assert_true(big_size >= http_size);
});

int main() {
    MunitTest tests[] = {
        munit_test("/http_size", test_http_size),
        munit_test("/big_size", test_big_size),
        munit_test("/comparison", test_big_larger_than_http),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("sizeof_enum", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
