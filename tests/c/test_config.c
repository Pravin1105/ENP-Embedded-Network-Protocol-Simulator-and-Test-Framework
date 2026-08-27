#include "ens/config.h"
#include "ens/types.h"
#include "test_framework.h"

void test_config_init_default(void) {
    ens_config_t config;
    ens_result_t res = ens_config_init_default(&config);
    ASSERT_EQ_INT(ENS_OK, res);

    ASSERT_EQ_INT(1518, config.max_frame_size);
    ASSERT_EQ_INT(8, config.descriptor_count);
    ASSERT_EQ_INT(16, config.buffer_count);
    ASSERT_TRUE(config.drop_foreign_unicast);
    ASSERT_EQ_INT(32, config.processing_queue_capacity);

    ens_mac_addr_t default_mac = {.bytes = {0x02, 0x00, 0x00, 0x00, 0x00, 0x01}};
    ASSERT_TRUE(ens_mac_addr_equal(&default_mac, &config.local_mac));
}

void test_config_validate_valid(void) {
    ens_config_t config;
    ens_config_init_default(&config);
    ASSERT_EQ_INT(ENS_OK, ens_config_validate(&config));
}

void test_config_validate_invalid(void) {
    ens_config_t config;
    ens_config_init_default(&config);

    // Null config
    ASSERT_EQ_INT(ENS_ERR_INVALID_ARGUMENT, ens_config_validate(NULL));

    // Invalid frame size
    config.max_frame_size = 10;
    ASSERT_EQ_INT(ENS_ERR_INVALID_ARGUMENT, ens_config_validate(&config));

    // Invalid descriptor count
    ens_config_init_default(&config);
    config.descriptor_count = 0;
    ASSERT_EQ_INT(ENS_ERR_INVALID_ARGUMENT, ens_config_validate(&config));

    // Invalid buffer count
    ens_config_init_default(&config);
    config.buffer_count = 0;
    ASSERT_EQ_INT(ENS_ERR_INVALID_ARGUMENT, ens_config_validate(&config));
}
