#include "ens/frame.h"
#include "test_framework.h"

void test_frame_init_and_validation(void) {
    uint8_t sample_data[60] = {0};
    ens_frame_t frame;

    // Test invalid init
    ASSERT_EQ_INT(ENS_ERR_INVALID_ARGUMENT, ens_frame_init(NULL, 1, 1, sample_data, 60));
    ASSERT_EQ_INT(ENS_ERR_INVALID_ARGUMENT, ens_frame_init(&frame, 1, 1, NULL, 60));

    // Test valid init
    ASSERT_EQ_INT(ENS_OK, ens_frame_init(&frame, 42, 1, sample_data, 60));
    ASSERT_EQ_INT(42, frame.id);
    ASSERT_EQ_INT(1, frame.seq);
    ASSERT_EQ_INT(60, frame.len);
    ASSERT_EQ_INT(ENS_STATUS_ACCEPTED, frame.status);
    ASSERT_EQ_INT(ENS_DROP_NONE, frame.drop_reason);

    // Validate valid length
    ASSERT_EQ_INT(ENS_OK, ens_frame_validate_length(&frame, 1518));

    // Validate frame too short (< 14 bytes)
    frame.len = 13;
    ASSERT_EQ_INT(ENS_ERR_FRAME_TOO_SHORT, ens_frame_validate_length(&frame, 1518));

    // Validate frame too large (> max_len)
    frame.len = 1519;
    ASSERT_EQ_INT(ENS_ERR_FRAME_TOO_LARGE, ens_frame_validate_length(&frame, 1518));
}
