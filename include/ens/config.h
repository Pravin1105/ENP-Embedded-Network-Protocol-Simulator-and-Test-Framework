#ifndef ENS_CONFIG_H
#define ENS_CONFIG_H

#include "ens/result.h"
#include "ens/types.h"

typedef struct {
    ens_mac_addr_t local_mac;
    size_t max_frame_size;
    size_t descriptor_count;
    size_t buffer_count;
    bool drop_foreign_unicast;
    size_t processing_queue_capacity;
} ens_config_t;

ens_result_t ens_config_init_default(ens_config_t *config);
ens_result_t ens_config_validate(const ens_config_t *config);

#endif /* ENS_CONFIG_H */
