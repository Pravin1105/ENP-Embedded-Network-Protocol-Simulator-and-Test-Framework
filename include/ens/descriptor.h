#ifndef ENS_DESCRIPTOR_H
#define ENS_DESCRIPTOR_H

#include "ens/result.h"
#include "ens/types.h"

typedef enum {
    ENS_DESC_AVAILABLE = 0,
    ENS_DESC_HARDWARE_OWNED,
    ENS_DESC_SOFTWARE_OWNED,
    ENS_DESC_PROCESSING
} ens_desc_state_t;

typedef struct {
    size_t index;
    ens_desc_state_t state;
    size_t buffer_index;
    size_t frame_len;
    ens_status_t status;
    ens_drop_reason_t drop_reason;
} ens_descriptor_t;

const char *ens_desc_state_to_string(ens_desc_state_t state);
ens_result_t ens_descriptor_init(ens_descriptor_t *desc, size_t index);
ens_result_t ens_descriptor_transition(ens_descriptor_t *desc, ens_desc_state_t next_state);

#endif /* ENS_DESCRIPTOR_H */
