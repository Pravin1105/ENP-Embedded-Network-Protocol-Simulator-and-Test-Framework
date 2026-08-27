#ifndef ENS_BUFFER_POOL_H
#define ENS_BUFFER_POOL_H

#include "ens/result.h"
#include "ens/types.h"

#define ENS_BUFFER_POOL_MAX_BUFFERS 2048
#define ENS_BUFFER_MAX_FRAME_SIZE 1518

typedef struct {
    size_t index;
    bool is_allocated;
    size_t length;
    uint8_t data[ENS_BUFFER_MAX_FRAME_SIZE];
} ens_buffer_t;

typedef struct {
    ens_buffer_t buffers[ENS_BUFFER_POOL_MAX_BUFFERS];
    size_t buffer_count;
    size_t max_buffer_size;
    size_t allocated_count;
} ens_buffer_pool_t;

ens_result_t ens_buffer_pool_init(ens_buffer_pool_t *pool, size_t buffer_count, size_t max_buffer_size);
ens_result_t ens_buffer_pool_acquire(ens_buffer_pool_t *pool, size_t *out_buffer_index, uint8_t **out_buffer_ptr);
ens_result_t ens_buffer_pool_release(ens_buffer_pool_t *pool, size_t buffer_index);
ens_buffer_t *ens_buffer_pool_get(ens_buffer_pool_t *pool, size_t buffer_index);
size_t ens_buffer_pool_available_count(const ens_buffer_pool_t *pool);

#endif /* ENS_BUFFER_POOL_H */
