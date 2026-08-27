#include "ens/frame.h"

ens_result_t ens_frame_init(ens_frame_t *frame, uint64_t id, uint64_t seq, const uint8_t *data, size_t len) {
    if (!frame || !data) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    frame->id = id;
    frame->seq = seq;
    frame->data = data;
    frame->len = len;
    frame->status = ENS_STATUS_ACCEPTED;
    frame->drop_reason = ENS_DROP_NONE;

    return ENS_OK;
}

ens_result_t ens_frame_validate_length(const ens_frame_t *frame, size_t max_len) {
    if (!frame) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (frame->len < ENS_ETH_MIN_LEN) {
        return ENS_ERR_FRAME_TOO_SHORT;
    }

    if (frame->len > max_len) {
        return ENS_ERR_FRAME_TOO_LARGE;
    }

    return ENS_OK;
}
