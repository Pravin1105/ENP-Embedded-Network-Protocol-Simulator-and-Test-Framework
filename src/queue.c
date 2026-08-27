#include "ens/queue.h"

ens_result_t ens_queue_init(ens_queue_t *q, size_t capacity) {
    if (!q || capacity == 0 || capacity > ENS_QUEUE_MAX_CAPACITY) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    q->capacity = capacity;
    q->head = 0;
    q->tail = 0;
    q->count = 0;

    for (size_t i = 0; i < capacity; i++) {
        q->items[i].descriptor_index = SIZE_MAX;
        q->items[i].buffer_index = SIZE_MAX;
    }

    return ENS_OK;
}

ens_result_t ens_queue_push(ens_queue_t *q, size_t descriptor_index, size_t buffer_index) {
    if (!q) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (q->count >= q->capacity) {
        return ENS_ERR_QUEUE_FULL;
    }

    q->items[q->tail].descriptor_index = descriptor_index;
    q->items[q->tail].buffer_index = buffer_index;
    q->tail = (q->tail + 1) % q->capacity;
    q->count++;

    return ENS_OK;
}

ens_result_t ens_queue_pop(ens_queue_t *q, size_t *out_descriptor_index, size_t *out_buffer_index) {
    if (!q || !out_descriptor_index || !out_buffer_index) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (q->count == 0) {
        return ENS_ERR_INVALID_STATE;
    }

    *out_descriptor_index = q->items[q->head].descriptor_index;
    *out_buffer_index = q->items[q->head].buffer_index;
    q->head = (q->head + 1) % q->capacity;
    q->count--;

    return ENS_OK;
}

bool ens_queue_is_full(const ens_queue_t *q) {
    if (!q) {
        return false;
    }
    return q->count >= q->capacity;
}

bool ens_queue_is_empty(const ens_queue_t *q) {
    if (!q) {
        return true;
    }
    return q->count == 0;
}

size_t ens_queue_count(const ens_queue_t *q) {
    if (!q) {
        return 0;
    }
    return q->count;
}
