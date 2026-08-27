#include "ens/config.h"

ens_result_t ens_config_init_default(ens_config_t *config) {
    if (!config) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    // Default locally administered unicast MAC: 02:00:00:00:00:01
    config->local_mac.bytes[0] = 0x02;
    config->local_mac.bytes[1] = 0x00;
    config->local_mac.bytes[2] = 0x00;
    config->local_mac.bytes[3] = 0x00;
    config->local_mac.bytes[4] = 0x00;
    config->local_mac.bytes[5] = 0x01;

    config->max_frame_size = ENS_ETH_DEFAULT_MAX_LEN;
    config->descriptor_count = 8;
    config->buffer_count = 16;
    config->drop_foreign_unicast = true;
    config->processing_queue_capacity = 32;

    return ENS_OK;
}

ens_result_t ens_config_validate(const ens_config_t *config) {
    if (!config) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (config->max_frame_size < ENS_ETH_MIN_LEN || config->max_frame_size > 65535) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (config->descriptor_count == 0 || config->descriptor_count > 1024) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (config->buffer_count == 0 || config->buffer_count > 2048) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    if (config->processing_queue_capacity == 0 || config->processing_queue_capacity > 4096) {
        return ENS_ERR_INVALID_ARGUMENT;
    }

    return ENS_OK;
}
