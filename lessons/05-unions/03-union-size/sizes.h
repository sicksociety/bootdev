#pragma once

#include <stddef.h>

// Union with three long int members
union SensorData {
    long int temperature;
    long int humidity;
    long int pressure;
};

// Union with arrays and a nested struct
union PacketPayload {
    char text[256];
    unsigned char binary[256];
    struct ImageData {
        int width;
        int height;
        unsigned char data[1024];
    } image;
};

// Union with different item types (game inventory example)
union Item {
    struct {
        int damage;
        int range;
        int size;
    } weapon;
    struct {
        int healingAmount;
        int duration;
    } potion;
    struct {
        int doorID;
    } key;
};

// TODO: Implement these functions in sizes.c
size_t get_sensor_size(void);
size_t get_item_size(void);
size_t get_packet_size(void);
