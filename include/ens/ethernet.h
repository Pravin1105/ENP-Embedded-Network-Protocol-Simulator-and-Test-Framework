#ifndef ENS_ETHERNET_H
#define ENS_ETHERNET_H

#include "ens/result.h"
#include "ens/types.h"

typedef struct {
    ens_mac_addr_t dst_mac;
    ens_mac_addr_t src_mac;
    uint16_t ethertype;
    const uint8_t *payload;
    size_t payload_len;
} ens_ethernet_header_t;

ens_result_t ens_parse_ethernet(const uint8_t *frame_data, size_t frame_len, ens_ethernet_header_t *hdr);

#endif /* ENS_ETHERNET_H */
