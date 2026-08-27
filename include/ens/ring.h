#ifndef ENS_RING_H
#define ENS_RING_H

#include "ens/descriptor.h"
#include "ens/result.h"
#include "ens/types.h"

#define ENS_RING_MAX_CAPACITY 1024

typedef struct {
    ens_descriptor_t descriptors[ENS_RING_MAX_CAPACITY];
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} ens_ring_t;

ens_result_t ens_ring_init(ens_ring_t *ring, size_t capacity);
ens_result_t ens_ring_acquire(ens_ring_t *ring, ens_descriptor_t **out_desc);
ens_result_t ens_ring_release(ens_ring_t *ring, ens_descriptor_t *desc);
size_t ens_ring_available_count(const ens_ring_t *ring);

#endif /* ENS_RING_H */
