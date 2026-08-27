#ifndef ENS_TYPES_H
#define ENS_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define ENS_ETH_ALEN 6
#define ENS_ETH_HEADER_LEN 14
#define ENS_ETH_MIN_LEN 14
#define ENS_ETH_DEFAULT_MAX_LEN 1518

#define ENS_ETHERTYPE_IPV4 0x0800
#define ENS_ETHERTYPE_ARP 0x0806
#define ENS_ETHERTYPE_IPV6 0x86DD

typedef struct {
    uint8_t bytes[ENS_ETH_ALEN];
} ens_mac_addr_t;

static inline bool ens_mac_addr_equal(const ens_mac_addr_t *a, const ens_mac_addr_t *b) {
    if (!a || !b) {
        return false;
    }
    return memcmp(a->bytes, b->bytes, ENS_ETH_ALEN) == 0;
}

static inline bool ens_mac_addr_is_broadcast(const ens_mac_addr_t *mac) {
    if (!mac) {
        return false;
    }
    for (size_t i = 0; i < ENS_ETH_ALEN; i++) {
        if (mac->bytes[i] != 0xFF) {
            return false;
        }
    }
    return true;
}

static inline bool ens_mac_addr_is_multicast(const ens_mac_addr_t *mac) {
    if (!mac) {
        return false;
    }
    // Multicast bit is bit 0 of the first octet
    return (mac->bytes[0] & 0x01) != 0;
}

#endif /* ENS_TYPES_H */
