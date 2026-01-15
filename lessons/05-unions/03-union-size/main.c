#include "../../include/munit.h"
#include "sizes.h"

munit_case(RUN, test_sensor_size, {
    size_t size = get_sensor_size();
    // long int is 8 bytes on 64-bit systems
    assert_true(size == sizeof(union SensorData));
    assert_true(size >= 8);
});

munit_case(RUN, test_item_size, {
    size_t size = get_item_size();
    // weapon struct is largest: 3 ints = 12 bytes
    assert_true(size == sizeof(union Item));
    assert_true(size >= 12);
});

munit_case(RUN, test_packet_size, {
    size_t size = get_packet_size();
    // ImageData is largest: 2 ints + 1024 bytes
    assert_true(size == sizeof(union PacketPayload));
    assert_true(size >= 1032);
});

munit_case(RUN, test_size_ordering, {
    // SensorData < Item < PacketPayload
    size_t sensor = get_sensor_size();
    size_t item = get_item_size();
    size_t packet = get_packet_size();
    
    assert_true(sensor <= item);
    assert_true(item < packet);
});

int main() {
    MunitTest tests[] = {
        munit_test("/sensor_size", test_sensor_size),
        munit_test("/item_size", test_item_size),
        munit_test("/packet_size", test_packet_size),
        munit_test("/size_ordering", test_size_ordering),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("union_size", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
