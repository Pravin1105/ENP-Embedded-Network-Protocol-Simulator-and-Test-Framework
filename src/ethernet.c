#include "ens/ethernet.h"

ens_result_t ens_parse_ethernet(const uint8_t *frame_data, size_t frame_len, ens_ethernet_header_t *hdr) {
    if (!frame_data || !hdr) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (frame_len < ENS_ETH_HEADER_LEN) {
        return ENS_ERR_FRAME_TOO_SHORT;
    }

    memcpy(hdr->dst_mac.bytes, &frame_data[0], ENS_ETH_ALEN);
    memcpy(hdr->src_mac.bytes, &frame_data[6], ENS_ETH_ALEN);

    hdr->ethertype = (uint16_t)(((uint16_t)frame_data[12] << 8) | (uint16_t)frame_data[13]);
    hdr->payload = frame_data + ENS_ETH_HEADER_LEN;
    hdr->payload_len = frame_len - ENS_ETH_HEADER_LEN;

    return ENS_OK;
}
