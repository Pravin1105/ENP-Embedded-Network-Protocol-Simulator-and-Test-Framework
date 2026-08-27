#ifndef ENS_FRAME_H
#define ENS_FRAME_H

#include "ens/result.h"
#include "ens/types.h"

typedef struct {
    uint64_t id;
    uint64_t seq;
    size_t len;
    const uint8_t *data;
    ens_status_t status;
    ens_drop_reason_t drop_reason;
} ens_frame_t;

ens_result_t ens_frame_init(ens_frame_t *frame, uint64_t id, uint64_t seq, const uint8_t *data, size_t len);
ens_result_t ens_frame_validate_length(const ens_frame_t *frame, size_t max_len);

#endif /* ENS_FRAME_H */
