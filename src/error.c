#include "ens/error.h"

const char *ens_result_to_string(ens_result_t result) {
    switch (result) {
        case ENS_OK:
            return "OK";
        case ENS_ERR_INVALID_ARGUMENT:
            return "INVALID_ARGUMENT";
        case ENS_ERR_FRAME_TOO_SHORT:
            return "FRAME_TOO_SHORT";
        case ENS_ERR_FRAME_TOO_LARGE:
            return "FRAME_TOO_LARGE";
        case ENS_ERR_DESCRIPTOR_UNAVAILABLE:
            return "DESCRIPTOR_UNAVAILABLE";
        case ENS_ERR_BUFFER_UNAVAILABLE:
            return "BUFFER_UNAVAILABLE";
        case ENS_ERR_QUEUE_FULL:
            return "QUEUE_FULL";
        case ENS_ERR_INVALID_STATE:
            return "INVALID_STATE";
        case ENS_ERR_INTERNAL:
            return "INTERNAL_ERROR";
        default:
            return "UNKNOWN_RESULT";
    }
}

const char *ens_drop_reason_to_string(ens_drop_reason_t reason) {
    switch (reason) {
        case ENS_DROP_NONE:
            return "NONE";
        case ENS_DROP_FRAME_TOO_SHORT:
            return "FRAME_TOO_SHORT";
        case ENS_DROP_FRAME_TOO_LARGE:
            return "FRAME_TOO_LARGE";
        case ENS_DROP_FOREIGN_UNICAST:
            return "FOREIGN_UNICAST";
        case ENS_DROP_DESCRIPTOR_UNAVAILABLE:
            return "DESCRIPTOR_UNAVAILABLE";
        case ENS_DROP_BUFFER_UNAVAILABLE:
            return "BUFFER_UNAVAILABLE";
        case ENS_DROP_QUEUE_FULL:
            return "QUEUE_FULL";
        case ENS_DROP_INVALID_STATE:
            return "INVALID_STATE";
        case ENS_DROP_INTERNAL_ERROR:
            return "INTERNAL_ERROR";
        default:
            return "UNKNOWN_DROP_REASON";
    }
}

const char *ens_status_to_string(ens_status_t status) {
    switch (status) {
        case ENS_STATUS_ACCEPTED:
            return "ACCEPTED";
        case ENS_STATUS_DROPPED:
            return "DROPPED";
        case ENS_STATUS_REJECTED:
            return "REJECTED";
        default:
            return "UNKNOWN_STATUS";
    }
}

const char *ens_dest_class_to_string(ens_dest_class_t dest_class) {
    switch (dest_class) {
        case ENS_DEST_LOCAL_UNICAST:
            return "LOCAL_UNICAST";
        case ENS_DEST_BROADCAST:
            return "BROADCAST";
        case ENS_DEST_MULTICAST:
            return "MULTICAST";
        case ENS_DEST_FOREIGN_UNICAST:
            return "FOREIGN_UNICAST";
        case ENS_DEST_UNKNOWN:
        default:
            return "UNKNOWN_DESTINATION";
    }
}

const char *ens_ethertype_class_to_string(ens_ethertype_class_t ethertype_class) {
    switch (ethertype_class) {
        case ENS_ETHERTYPE_CLASS_IPV4:
            return "IPV4";
        case ENS_ETHERTYPE_CLASS_ARP:
            return "ARP";
        case ENS_ETHERTYPE_CLASS_IPV6:
            return "IPV6";
        case ENS_ETHERTYPE_CLASS_UNKNOWN:
        default:
            return "UNKNOWN_ETHERTYPE";
    }
}
