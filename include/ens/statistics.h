#ifndef ENS_STATISTICS_H
#define ENS_STATISTICS_H

#include "ens/result.h"
#include "ens/types.h"

typedef struct {
    uint64_t frames_injected;
    uint64_t frames_accepted;
    uint64_t frames_dropped;
    uint64_t frames_malformed;
    uint64_t frames_foreign_unicast;
    uint64_t frames_unknown_ethertype;
    uint64_t descriptor_exhaustion;
    uint64_t buffer_exhaustion;
    uint64_t queue_overflow;
    uint64_t internal_errors;
} ens_stats_t;

ens_result_t ens_stats_init(ens_stats_t *stats);
ens_result_t ens_stats_update(
    ens_stats_t *stats,
    ens_status_t status,
    ens_drop_reason_t drop_reason,
    ens_dest_class_t dest_class,
    ens_ethertype_class_t ethertype_class
);
bool ens_stats_validate_invariant(const ens_stats_t *stats);

#endif /* ENS_STATISTICS_H */
