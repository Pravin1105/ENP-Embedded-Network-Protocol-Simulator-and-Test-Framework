#include "ens/ethernet.h"
#include "test_framework.h"

void test_ethernet_parse_valid(void) {
    // 14-byte Ethernet frame: Dst 02:00:00:00:00:01, Src 10:20:30:40:50:60, EtherType 0x0800 (IPv4)
    uint8_t frame_bytes[20] = {
        0x02, 0x00, 0x00, 0x00, 0x00, 0x01,
        0x10, 0x20, 0x30, 0x40, 0x50, 0x60,
        0x08, 0x00,
        0xDE, 0xAD, 0xBE, 0xEF, 0x12, 0x34
    };

    ens_ethernet_header_t hdr;
    ASSERT_EQ_INT(ENS_OK, ens_parse_ethernet(frame_bytes, sizeof(frame_bytes), &hdr));

    ens_mac_addr_t expected_dst = {.bytes = {0x02, 0x00, 0x00, 0x00, 0x00, 0x01}};
    ens_mac_addr_t expected_src = {.bytes = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60}};

    ASSERT_TRUE(ens_mac_addr_equal(&expected_dst, &hdr.dst_mac));
    ASSERT_TRUE(ens_mac_addr_equal(&expected_src, &hdr.src_mac));
    ASSERT_EQ_INT(0x0800, hdr.ethertype);
    ASSERT_EQ_INT(6, hdr.payload_len);
    ASSERT_EQ_INT(0xDE, hdr.payload[0]);
}

void test_ethernet_parse_short(void) {
    // 13-byte frame (1 byte short)
    uint8_t short_bytes[13] = {0};
    ens_ethernet_header_t hdr;

    ASSERT_EQ_INT(ENS_ERR_FRAME_TOO_SHORT, ens_parse_ethernet(short_bytes, 13, &hdr));
}

void test_ethernet_parse_null(void) {
    uint8_t dummy[14] = {0};
    ens_ethernet_header_t hdr;

    ASSERT_EQ_INT(ENS_ERR_INVALID_ARGUMENT, ens_parse_ethernet(NULL, 14, &hdr));
    ASSERT_EQ_INT(ENS_ERR_INVALID_ARGUMENT, ens_parse_ethernet(dummy, 14, NULL));
}
