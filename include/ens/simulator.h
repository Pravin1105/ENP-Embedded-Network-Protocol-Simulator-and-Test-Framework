#ifndef ENS_SIMULATOR_H
#define ENS_SIMULATOR_H

#include "ens/buffer_pool.h"
#include "ens/classifier.h"
#include "ens/config.h"
#include "ens/descriptor.h"
#include "ens/ethernet.h"
#include "ens/frame.h"
#include "ens/queue.h"
#include "ens/result.h"
#include "ens/ring.h"
#include "ens/statistics.h"

typedef struct {
    uint64_t frame_id;
    uint64_t seq;
    size_t frame_len;
    ens_status_t status;
    ens_drop_reason_t drop_reason;
    ens_dest_class_t dest_class;
    ens_ethertype_class_t ethertype_class;
    size_t descriptor_index;
    size_t buffer_index;
} ens_frame_result_t;

typedef struct {
    ens_config_t config;
    ens_ring_t ring;
    ens_buffer_pool_t buffer_pool;
    ens_queue_t queue;
    ens_stats_t stats;
    uint64_t next_seq;
    bool initialized;
} ens_simulator_t;

ens_result_t ens_simulator_init(ens_simulator_t *sim, const ens_config_t *config);
ens_result_t ens_simulator_inject(
    ens_simulator_t *sim,
    uint64_t frame_id,
    const uint8_t *frame_data,
    size_t frame_len,
    ens_frame_result_t *out_result
);
ens_result_t ens_simulator_get_stats(const ens_simulator_t *sim, ens_stats_t *out_stats);
ens_result_t ens_simulator_reset(ens_simulator_t *sim);

#endif /* ENS_SIMULATOR_H */
