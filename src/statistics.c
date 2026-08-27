#include "ens/statistics.h"

ens_result_t ens_stats_init(ens_stats_t *stats) {
    if (!stats) {
        return ENS_ERR_INVALID_ARGUMENT;
    }
    memset(stats, 0, sizeof(ens_stats_t));
    return ENS_OK;
}

ens_result_t ens_stats_update(
    ens_stats_t *stats,
    ens_status_t status,
    ens_drop_reason_t drop_reason,
    ens_dest_class_t dest_class,
    ens_ethertype_class_t ethertype_class
) {
    if (!stats) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (status == ENS_STATUS_ACCEPTED) {
        stats->frames_accepted++;
    } else {
        stats->frames_dropped++;
    }

    if (drop_reason == ENS_DROP_FRAME_TOO_SHORT) {
        stats->frames_malformed++;
    } else if (drop_reason == ENS_DROP_FOREIGN_UNICAST) {
        stats->frames_foreign_unicast++;
    } else if (drop_reason == ENS_DROP_DESCRIPTOR_UNAVAILABLE) {
        stats->descriptor_exhaustion++;
    } else if (drop_reason == ENS_DROP_BUFFER_UNAVAILABLE) {
        stats->buffer_exhaustion++;
    } else if (drop_reason == ENS_DROP_QUEUE_FULL) {
        stats->queue_overflow++;
    } else if (drop_reason == ENS_DROP_INVALID_STATE || drop_reason == ENS_DROP_INTERNAL_ERROR) {
        stats->internal_errors++;
    }

    (void)dest_class; // Reserved for specific counters if needed

    if (ethertype_class == ENS_ETHERTYPE_CLASS_UNKNOWN) {
        stats->frames_unknown_ethertype++;
    }

    return ENS_OK;
}

bool ens_stats_validate_invariant(const ens_stats_t *stats) {
    if (!stats) {
        return false;
    }
    return stats->frames_injected == (stats->frames_accepted + stats->frames_dropped);
}
