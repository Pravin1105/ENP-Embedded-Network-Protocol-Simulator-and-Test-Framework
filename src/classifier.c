#include "ens/classifier.h"

ens_result_t ens_classify_destination(
    const ens_mac_addr_t *dst_mac,
    const ens_mac_addr_t *local_mac,
    bool drop_foreign_unicast,
    ens_dest_class_t *out_class,
    ens_status_t *out_status,
    ens_drop_reason_t *out_drop_reason
) {
    if (!dst_mac || !local_mac || !out_class || !out_status || !out_drop_reason) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (ens_mac_addr_is_broadcast(dst_mac)) {
        *out_class = ENS_DEST_BROADCAST;
        *out_status = ENS_STATUS_ACCEPTED;
        *out_drop_reason = ENS_DROP_NONE;
        return ENS_OK;
    }

    if (ens_mac_addr_is_multicast(dst_mac)) {
        *out_class = ENS_DEST_MULTICAST;
        *out_status = ENS_STATUS_ACCEPTED;
        *out_drop_reason = ENS_DROP_NONE;
        return ENS_OK;
    }

    if (ens_mac_addr_equal(dst_mac, local_mac)) {
        *out_class = ENS_DEST_LOCAL_UNICAST;
        *out_status = ENS_STATUS_ACCEPTED;
        *out_drop_reason = ENS_DROP_NONE;
        return ENS_OK;
    }

    // Foreign unicast
    *out_class = ENS_DEST_FOREIGN_UNICAST;
    if (drop_foreign_unicast) {
        *out_status = ENS_STATUS_DROPPED;
        *out_drop_reason = ENS_DROP_FOREIGN_UNICAST;
    } else {
        *out_status = ENS_STATUS_ACCEPTED;
        *out_drop_reason = ENS_DROP_NONE;
    }

    return ENS_OK;
}

ens_result_t ens_classify_ethertype(
    uint16_t ethertype,
    ens_ethertype_class_t *out_class
) {
    if (!out_class) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    switch (ethertype) {
        case ENS_ETHERTYPE_IPV4:
            *out_class = ENS_ETHERTYPE_CLASS_IPV4;
            break;
        case ENS_ETHERTYPE_ARP:
            *out_class = ENS_ETHERTYPE_CLASS_ARP;
            break;
        case ENS_ETHERTYPE_IPV6:
            *out_class = ENS_ETHERTYPE_CLASS_IPV6;
            break;
        default:
            *out_class = ENS_ETHERTYPE_CLASS_UNKNOWN;
            break;
    }

    return ENS_OK;
}
