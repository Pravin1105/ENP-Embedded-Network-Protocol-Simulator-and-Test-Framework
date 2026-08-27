#include "ens/buffer_pool.h"

ens_result_t ens_buffer_pool_init(ens_buffer_pool_t *pool, size_t buffer_count, size_t max_buffer_size) {
    if (!pool || buffer_count == 0 || buffer_count > ENS_BUFFER_POOL_MAX_BUFFERS) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (max_buffer_size < ENS_ETH_MIN_LEN || max_buffer_size > ENS_BUFFER_MAX_FRAME_SIZE) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    pool->buffer_count = buffer_count;
    pool->max_buffer_size = max_buffer_size;
    pool->allocated_count = 0;

    for (size_t i = 0; i < buffer_count; i++) {
        pool->buffers[i].index = i;
        pool->buffers[i].is_allocated = false;
        pool->buffers[i].length = 0;
        memset(pool->buffers[i].data, 0, ENS_BUFFER_MAX_FRAME_SIZE);
    }

    return ENS_OK;
}

ens_result_t ens_buffer_pool_acquire(ens_buffer_pool_t *pool, size_t *out_buffer_index, uint8_t **out_buffer_ptr) {
    if (!pool || !out_buffer_index || !out_buffer_ptr) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (pool->allocated_count >= pool->buffer_count) {
        return ENS_ERR_BUFFER_UNAVAILABLE;
    }

    for (size_t i = 0; i < pool->buffer_count; i++) {
        if (!pool->buffers[i].is_allocated) {
            pool->buffers[i].is_allocated = true;
            pool->allocated_count++;
            *out_buffer_index = i;
            *out_buffer_ptr = pool->buffers[i].data;
            return ENS_OK;
        }
    }

    return ENS_ERR_BUFFER_UNAVAILABLE;
}

ens_result_t ens_buffer_pool_release(ens_buffer_pool_t *pool, size_t buffer_index) {
    if (!pool || buffer_index >= pool->buffer_count) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    ens_buffer_t *buf = &pool->buffers[buffer_index];
    if (!buf->is_allocated) {
        return ENS_ERR_INVALID_STATE;
    }

    buf->is_allocated = false;
    buf->length = 0;
    pool->allocated_count--;

    return ENS_OK;
}

ens_buffer_t *ens_buffer_pool_get(ens_buffer_pool_t *pool, size_t buffer_index) {
    if (!pool || buffer_index >= pool->buffer_count) {
        return NULL;
    }
    return &pool->buffers[buffer_index];
}

size_t ens_buffer_pool_available_count(const ens_buffer_pool_t *pool) {
    if (!pool) {
        return 0;
    }
    if (pool->buffer_count < pool->allocated_count) {
        return 0;
    }
    return pool->buffer_count - pool->allocated_count;
}
