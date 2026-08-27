#ifndef ENS_QUEUE_H
#define ENS_QUEUE_H

#include <stdbool.h>
#include "ens/result.h"
#include "ens/types.h"

#define ENS_QUEUE_MAX_CAPACITY 4096

typedef struct {
    size_t descriptor_index;
    size_t buffer_index;
} ens_queue_item_t;

typedef struct {
    ens_queue_item_t items[ENS_QUEUE_MAX_CAPACITY];
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} ens_queue_t;

ens_result_t ens_queue_init(ens_queue_t *q, size_t capacity);
ens_result_t ens_queue_push(ens_queue_t *q, size_t descriptor_index, size_t buffer_index);
ens_result_t ens_queue_pop(ens_queue_t *q, size_t *out_descriptor_index, size_t *out_buffer_index);
bool ens_queue_is_full(const ens_queue_t *q);
bool ens_queue_is_empty(const ens_queue_t *q);
size_t ens_queue_count(const ens_queue_t *q);

#endif /* ENS_QUEUE_H */
