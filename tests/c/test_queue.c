#include "ens/queue.h"
#include "ens/simulator.h"
#include "test_framework.h"

void test_queue_push_pop_fifo(void) {
    ens_queue_t q;
    ASSERT_EQ_INT(ENS_OK, ens_queue_init(&q, 4));
    ASSERT_TRUE(ens_queue_is_empty(&q));
    ASSERT_FALSE(ens_queue_is_full(&q));
    ASSERT_EQ_INT(0, ens_queue_count(&q));

    for (size_t i = 0; i < 4; i++) {
        ASSERT_EQ_INT(ENS_OK, ens_queue_push(&q, i, i + 10));
    }

    ASSERT_TRUE(ens_queue_is_full(&q));
    ASSERT_EQ_INT(4, ens_queue_count(&q));

    // Queue overflow check
    ASSERT_EQ_INT(ENS_ERR_QUEUE_FULL, ens_queue_push(&q, 99, 99));

    // Pop FIFO check
    size_t desc_idx, buf_idx;
    for (size_t i = 0; i < 4; i++) {
        ASSERT_EQ_INT(ENS_OK, ens_queue_pop(&q, &desc_idx, &buf_idx));
        ASSERT_EQ_INT(i, desc_idx);
        ASSERT_EQ_INT(i + 10, buf_idx);
    }

    ASSERT_TRUE(ens_queue_is_empty(&q));
    ASSERT_EQ_INT(ENS_ERR_INVALID_STATE, ens_queue_pop(&q, &desc_idx, &buf_idx));
}

void test_simulator_queue_overflow(void) {
    ens_config_t config;
    ens_config_init_default(&config);
    config.processing_queue_capacity = 1; // Constrain queue capacity

    ens_simulator_t sim;
    ASSERT_EQ_INT(ENS_OK, ens_simulator_init(&sim, &config));

    // Manually fill processing queue
    ASSERT_EQ_INT(ENS_OK, ens_queue_push(&sim.queue, 0, 0));

    uint8_t valid_frame[60] = {
        0x02, 0x00, 0x00, 0x00, 0x00, 0x01,
        0x10, 0x20, 0x30, 0x40, 0x50, 0x60,
        0x08, 0x00
    };

    ens_frame_result_t res;
    ASSERT_EQ_INT(ENS_OK, ens_simulator_inject(&sim, 201, valid_frame, 60, &res));
    ASSERT_EQ_INT(ENS_STATUS_DROPPED, res.status);
    ASSERT_EQ_INT(ENS_DROP_QUEUE_FULL, res.drop_reason);

    ens_stats_t stats;
    ens_simulator_get_stats(&sim, &stats);
    ASSERT_EQ_INT(1, stats.queue_overflow);
    ASSERT_TRUE(ens_stats_validate_invariant(&stats));
}
