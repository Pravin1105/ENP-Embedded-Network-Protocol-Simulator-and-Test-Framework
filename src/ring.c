#include "ens/ring.h"

ens_result_t ens_ring_init(ens_ring_t *ring, size_t capacity) {
    if (!ring || capacity == 0 || capacity > ENS_RING_MAX_CAPACITY) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    ring->capacity = capacity;
    ring->head = 0;
    ring->tail = 0;
    ring->count = 0;

    for (size_t i = 0; i < capacity; i++) {
        ens_result_t res = ens_descriptor_init(&ring->descriptors[i], i);
        if (res != ENS_OK) {
            return res;
        }
    }

    return ENS_OK;
}

ens_result_t ens_ring_acquire(ens_ring_t *ring, ens_descriptor_t **out_desc) {
    if (!ring || !out_desc) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (ring->count >= ring->capacity) {
        return ENS_ERR_DESCRIPTOR_UNAVAILABLE;
    }

    ens_descriptor_t *desc = &ring->descriptors[ring->head];
    if (desc->state != ENS_DESC_AVAILABLE) {
        return ENS_ERR_INVALID_STATE;
    }

    ens_result_t res = ens_descriptor_transition(desc, ENS_DESC_HARDWARE_OWNED);
    if (res != ENS_OK) {
        return res;
    }

    ring->head = (ring->head + 1) % ring->capacity;
    ring->count++;
    *out_desc = desc;

    return ENS_OK;
}

ens_result_t ens_ring_release(ens_ring_t *ring, ens_descriptor_t *desc) {
    if (!ring || !desc) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (ring->count == 0) {
        return ENS_ERR_INVALID_STATE;
    }

    if (desc->state != ENS_DESC_PROCESSING) {
        return ENS_ERR_INVALID_STATE;
    }

    ens_result_t res = ens_descriptor_transition(desc, ENS_DESC_AVAILABLE);
    if (res != ENS_OK) {
        return res;
    }

    desc->buffer_index = SIZE_MAX;
    desc->frame_len = 0;
    desc->status = ENS_STATUS_ACCEPTED;
    desc->drop_reason = ENS_DROP_NONE;

    ring->tail = (ring->tail + 1) % ring->capacity;
    ring->count--;

    return ENS_OK;
}

size_t ens_ring_available_count(const ens_ring_t *ring) {
    if (!ring) {
        return 0;
    }
    if (ring->capacity < ring->count) {
        return 0;
    }
    return ring->capacity - ring->count;
}
