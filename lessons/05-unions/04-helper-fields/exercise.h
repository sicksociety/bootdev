#pragma once

#include <stdint.h>

// TODO: Define a union called 'packet_header_t' with:
//
// 1. A struct member called 'tcp_header' containing:
//    - uint16_t src_port   (source port, 2 bytes)
//    - uint16_t dest_port  (destination port, 2 bytes)
//    - uint32_t seq_num    (sequence number, 4 bytes)
//
// 2. A uint8_t array called 'raw' with 8 elements
//    (allows accessing the same data as raw bytes)

// Placeholder - replace with your implementation
typedef union PacketHeader {
    struct {
        uint16_t src_port;
        uint16_t dest_port;
        uint32_t seq_num;
    } tcp_header;
    uint8_t raw[1];  // TODO: Change to raw[8]
} packet_header_t;
