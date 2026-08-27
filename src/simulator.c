#include "ens/simulator.h"

ens_result_t ens_simulator_init(ens_simulator_t *sim, const ens_config_t *config) {
    if (!sim) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    memset(sim, 0, sizeof(ens_simulator_t));

    if (config) {
        ens_result_t res = ens_config_validate(config);
        if (res != ENS_OK) {
            return res;
        }
        sim->config = *config;
    } else {
        ens_result_t res = ens_config_init_default(&sim->config);
        if (res != ENS_OK) {
            return res;
        }
    }

    ens_result_t res = ens_ring_init(&sim->ring, sim->config.descriptor_count);
    if (res != ENS_OK) {
        return res;
    }

    res = ens_buffer_pool_init(&sim->buffer_pool, sim->config.buffer_count, sim->config.max_frame_size);
    if (res != ENS_OK) {
        return res;
    }

    res = ens_queue_init(&sim->queue, sim->config.processing_queue_capacity);
    if (res != ENS_OK) {
        return res;
    }

    res = ens_stats_init(&sim->stats);
    if (res != ENS_OK) {
        return res;
    }

    sim->next_seq = 0;
    sim->initialized = true;

    return ENS_OK;
}

ens_result_t ens_simulator_inject(
    ens_simulator_t *sim,
    uint64_t frame_id,
    const uint8_t *frame_data,
    size_t frame_len,
    ens_frame_result_t *out_result
) {
    if (!sim || !sim->initialized || !frame_data || !out_result) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    sim->stats.frames_injected++;
    sim->next_seq++;

    out_result->frame_id = frame_id;
    out_result->seq = sim->next_seq;
    out_result->frame_len = frame_len;
    out_result->status = ENS_STATUS_ACCEPTED;
    out_result->drop_reason = ENS_DROP_NONE;
    out_result->dest_class = ENS_DEST_UNKNOWN;
    out_result->ethertype_class = ENS_ETHERTYPE_CLASS_UNKNOWN;
    out_result->descriptor_index = SIZE_MAX;
    out_result->buffer_index = SIZE_MAX;

    // Step 1: Check min frame size
    if (frame_len < ENS_ETH_MIN_LEN) {
        out_result->status = ENS_STATUS_DROPPED;
        out_result->drop_reason = ENS_DROP_FRAME_TOO_SHORT;
        ens_stats_update(&sim->stats, ENS_STATUS_DROPPED, ENS_DROP_FRAME_TOO_SHORT, ENS_DEST_UNKNOWN, ENS_ETHERTYPE_CLASS_UNKNOWN);
        return ENS_OK;
    }

    // Step 2: Check max frame size
    if (frame_len > sim->config.max_frame_size) {
        out_result->status = ENS_STATUS_DROPPED;
        out_result->drop_reason = ENS_DROP_FRAME_TOO_LARGE;
        ens_stats_update(&sim->stats, ENS_STATUS_DROPPED, ENS_DROP_FRAME_TOO_LARGE, ENS_DEST_UNKNOWN, ENS_ETHERTYPE_CLASS_UNKNOWN);
        return ENS_OK;
    }

    // Step 3: Acquire descriptor from ring
    ens_descriptor_t *desc = NULL;
    ens_result_t res = ens_ring_acquire(&sim->ring, &desc);
    if (res == ENS_ERR_DESCRIPTOR_UNAVAILABLE) {
        out_result->status = ENS_STATUS_DROPPED;
        out_result->drop_reason = ENS_DROP_DESCRIPTOR_UNAVAILABLE;
        ens_stats_update(&sim->stats, ENS_STATUS_DROPPED, ENS_DROP_DESCRIPTOR_UNAVAILABLE, ENS_DEST_UNKNOWN, ENS_ETHERTYPE_CLASS_UNKNOWN);
        return ENS_OK;
    }
    if (res != ENS_OK) {
        out_result->status = ENS_STATUS_REJECTED;
        out_result->drop_reason = ENS_DROP_INTERNAL_ERROR;
        ens_stats_update(&sim->stats, ENS_STATUS_REJECTED, ENS_DROP_INTERNAL_ERROR, ENS_DEST_UNKNOWN, ENS_ETHERTYPE_CLASS_UNKNOWN);
        return ENS_OK;
    }

    out_result->descriptor_index = desc->index;

    // Step 4: Acquire buffer from pool
    size_t buf_idx = SIZE_MAX;
    uint8_t *buf_ptr = NULL;
    res = ens_buffer_pool_acquire(&sim->buffer_pool, &buf_idx, &buf_ptr);
    if (res == ENS_ERR_BUFFER_UNAVAILABLE) {
        // Clean up descriptor before returning
        ens_descriptor_transition(desc, ENS_DESC_SOFTWARE_OWNED);
        ens_descriptor_transition(desc, ENS_DESC_PROCESSING);
        ens_ring_release(&sim->ring, desc);

        out_result->status = ENS_STATUS_DROPPED;
        out_result->drop_reason = ENS_DROP_BUFFER_UNAVAILABLE;
        ens_stats_update(&sim->stats, ENS_STATUS_DROPPED, ENS_DROP_BUFFER_UNAVAILABLE, ENS_DEST_UNKNOWN, ENS_ETHERTYPE_CLASS_UNKNOWN);
        return ENS_OK;
    }

    out_result->buffer_index = buf_idx;
    desc->buffer_index = buf_idx;
    desc->frame_len = frame_len;

    // Copy raw bytes into bounded packet buffer
    memcpy(buf_ptr, frame_data, frame_len);

    // Step 5: Push into processing queue
    res = ens_queue_push(&sim->queue, desc->index, buf_idx);
    if (res == ENS_ERR_QUEUE_FULL) {
        // Clean up buffer and descriptor
        ens_buffer_pool_release(&sim->buffer_pool, buf_idx);
        ens_descriptor_transition(desc, ENS_DESC_SOFTWARE_OWNED);
        ens_descriptor_transition(desc, ENS_DESC_PROCESSING);
        ens_ring_release(&sim->ring, desc);

        out_result->status = ENS_STATUS_DROPPED;
        out_result->drop_reason = ENS_DROP_QUEUE_FULL;
        ens_stats_update(&sim->stats, ENS_STATUS_DROPPED, ENS_DROP_QUEUE_FULL, ENS_DEST_UNKNOWN, ENS_ETHERTYPE_CLASS_UNKNOWN);
        return ENS_OK;
    }

    // Pop from processing queue for execution
    size_t pop_desc_idx = SIZE_MAX, pop_buf_idx = SIZE_MAX;
    ens_queue_pop(&sim->queue, &pop_desc_idx, &pop_buf_idx);

    // Step 6: Advance descriptor ownership
    ens_descriptor_transition(desc, ENS_DESC_SOFTWARE_OWNED);
    ens_descriptor_transition(desc, ENS_DESC_PROCESSING);

    // Step 7: Parse Ethernet header
    ens_ethernet_header_t hdr;
    res = ens_parse_ethernet(buf_ptr, frame_len, &hdr);
    if (res != ENS_OK) {
        out_result->status = ENS_STATUS_DROPPED;
        out_result->drop_reason = ENS_DROP_FRAME_TOO_SHORT;
        ens_stats_update(&sim->stats, ENS_STATUS_DROPPED, ENS_DROP_FRAME_TOO_SHORT, ENS_DEST_UNKNOWN, ENS_ETHERTYPE_CLASS_UNKNOWN);

        ens_ring_release(&sim->ring, desc);
        ens_buffer_pool_release(&sim->buffer_pool, buf_idx);
        return ENS_OK;
    }

    // Step 7: Classify destination MAC & EtherType
    ens_classify_destination(
        &hdr.dst_mac,
        &sim->config.local_mac,
        sim->config.drop_foreign_unicast,
        &out_result->dest_class,
        &out_result->status,
        &out_result->drop_reason
    );

    ens_classify_ethertype(hdr.ethertype, &out_result->ethertype_class);

    // Step 8: Update aggregate statistics
    ens_stats_update(
        &sim->stats,
        out_result->status,
        out_result->drop_reason,
        out_result->dest_class,
        out_result->ethertype_class
    );

    // Step 9: Release resources (Descriptor & Buffer)
    ens_ring_release(&sim->ring, desc);
    ens_buffer_pool_release(&sim->buffer_pool, buf_idx);

    return ENS_OK;
}

ens_result_t ens_simulator_get_stats(const ens_simulator_t *sim, ens_stats_t *out_stats) {
    if (!sim || !sim->initialized || !out_stats) {
        return ENS_ERR_INVALID_ARGUMENT;
    }
    *out_stats = sim->stats;
    return ENS_OK;
}

ens_result_t ens_simulator_reset(ens_simulator_t *sim) {
    if (!sim || !sim->initialized) {
        return ENS_ERR_INVALID_ARGUMENT;
    }
    ens_config_t config = sim->config;
    return ens_simulator_init(sim, &config);
}
