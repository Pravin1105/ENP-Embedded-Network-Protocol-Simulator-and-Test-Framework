#include "ens/descriptor.h"

const char *ens_desc_state_to_string(ens_desc_state_t state) {
    switch (state) {
        case ENS_DESC_AVAILABLE:
            return "AVAILABLE";
        case ENS_DESC_HARDWARE_OWNED:
            return "HARDWARE_OWNED";
        case ENS_DESC_SOFTWARE_OWNED:
            return "SOFTWARE_OWNED";
        case ENS_DESC_PROCESSING:
            return "PROCESSING";
        default:
            return "UNKNOWN_DESC_STATE";
    }
}

ens_result_t ens_descriptor_init(ens_descriptor_t *desc, size_t index) {
    if (!desc) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    desc->index = index;
    desc->state = ENS_DESC_AVAILABLE;
    desc->buffer_index = SIZE_MAX;
    desc->frame_len = 0;
    desc->status = ENS_STATUS_ACCEPTED;
    desc->drop_reason = ENS_DROP_NONE;

    return ENS_OK;
}

ens_result_t ens_descriptor_transition(ens_descriptor_t *desc, ens_desc_state_t next_state) {
    if (!desc) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    bool valid = false;

    switch (desc->state) {
        case ENS_DESC_AVAILABLE:
            if (next_state == ENS_DESC_HARDWARE_OWNED) {
                valid = true;
            }
            break;

        case ENS_DESC_HARDWARE_OWNED:
            if (next_state == ENS_DESC_SOFTWARE_OWNED) {
                valid = true;
            }
            break;

        case ENS_DESC_SOFTWARE_OWNED:
            if (next_state == ENS_DESC_PROCESSING) {
                valid = true;
            }
            break;

        case ENS_DESC_PROCESSING:
            if (next_state == ENS_DESC_AVAILABLE) {
                valid = true;
            }
            break;

        default:
            valid = false;
            break;
    }

    if (!valid) {
        return ENS_ERR_INVALID_STATE;
    }

    desc->state = next_state;
    return ENS_OK;
}
