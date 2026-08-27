#include "ens/simulator.h"
#include "test_framework.h"

void test_simulator_full_receive_pipeline(void) {
    ens_simulator_t sim;
    ASSERT_EQ_INT(ENS_OK, ens_simulator_init(&sim, NULL)); // default config

    // Sample local IPv4 frame (60 bytes)
    uint8_t local_ipv4[60] = {
        0x02, 0x00, 0x00, 0x00, 0x00, 0x01, // Dst: Local MAC
        0x10, 0x20, 0x30, 0x40, 0x50, 0x60, // Src
        0x08, 0x00                          // EtherType: IPv4
    };

    ens_frame_result_t res;
    ASSERT_EQ_INT(ENS_OK, ens_simulator_inject(&sim, 101, local_ipv4, sizeof(local_ipv4), &res));

    ASSERT_EQ_INT(101, res.frame_id);
    ASSERT_EQ_INT(1, res.seq);
    ASSERT_EQ_INT(60, res.frame_len);
    ASSERT_EQ_INT(ENS_STATUS_ACCEPTED, res.status);
    ASSERT_EQ_INT(ENS_DROP_NONE, res.drop_reason);
    ASSERT_EQ_INT(ENS_DEST_LOCAL_UNICAST, res.dest_class);
    ASSERT_EQ_INT(ENS_ETHERTYPE_CLASS_IPV4, res.ethertype_class);
    ASSERT_EQ_INT(0, res.descriptor_index);
    ASSERT_EQ_INT(0, res.buffer_index);

    // Verify stats invariant
    ens_stats_t stats;
    ASSERT_EQ_INT(ENS_OK, ens_simulator_get_stats(&sim, &stats));
    ASSERT_EQ_INT(1, stats.frames_injected);
    ASSERT_EQ_INT(1, stats.frames_accepted);
    ASSERT_EQ_INT(0, stats.frames_dropped);
    ASSERT_TRUE(ens_stats_validate_invariant(&stats));
}

void test_simulator_short_and_foreign_frames(void) {
    ens_simulator_t sim;
    ens_simulator_init(&sim, NULL);

    // 1. Truncated frame (11 bytes)
    uint8_t short_frame[11] = {0};
    ens_frame_result_t res;
    ASSERT_EQ_INT(ENS_OK, ens_simulator_inject(&sim, 102, short_frame, 11, &res));
    ASSERT_EQ_INT(ENS_STATUS_DROPPED, res.status);
    ASSERT_EQ_INT(ENS_DROP_FRAME_TOO_SHORT, res.drop_reason);

    // 2. Foreign unicast frame (60 bytes)
    uint8_t foreign_frame[60] = {
        0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, // Dst: Foreign
        0x10, 0x20, 0x30, 0x40, 0x50, 0x60,
        0x08, 0x00
    };
    ASSERT_EQ_INT(ENS_OK, ens_simulator_inject(&sim, 103, foreign_frame, 60, &res));
    ASSERT_EQ_INT(ENS_STATUS_DROPPED, res.status);
    ASSERT_EQ_INT(ENS_DROP_FOREIGN_UNICAST, res.drop_reason);
    ASSERT_EQ_INT(ENS_DEST_FOREIGN_UNICAST, res.dest_class);

    // Invariant check
    ens_stats_t stats;
    ens_simulator_get_stats(&sim, &stats);
    ASSERT_EQ_INT(2, stats.frames_injected);
    ASSERT_EQ_INT(0, stats.frames_accepted);
    ASSERT_EQ_INT(2, stats.frames_dropped);
    ASSERT_TRUE(ens_stats_validate_invariant(&stats));
}

void test_simulator_resource_exhaustion(void) {
    ens_config_t config;
    ens_config_init_default(&config);
    config.descriptor_count = 2; // Constrain ring capacity to 2 descriptors
    config.buffer_count = 2;

    ens_simulator_t sim;
    ASSERT_EQ_INT(ENS_OK, ens_simulator_init(&sim, &config));

    // Fill ring by acquiring descriptors manually
    ens_descriptor_t *d1, *d2;
    ASSERT_EQ_INT(ENS_OK, ens_ring_acquire(&sim.ring, &d1));
    ASSERT_EQ_INT(ENS_OK, ens_ring_acquire(&sim.ring, &d2));

    uint8_t valid_frame[60] = {
        0x02, 0x00, 0x00, 0x00, 0x00, 0x01,
        0x10, 0x20, 0x30, 0x40, 0x50, 0x60,
        0x08, 0x00
    };

    ens_frame_result_t res;
    ASSERT_EQ_INT(ENS_OK, ens_simulator_inject(&sim, 104, valid_frame, 60, &res));
    ASSERT_EQ_INT(ENS_STATUS_DROPPED, res.status);
    ASSERT_EQ_INT(ENS_DROP_DESCRIPTOR_UNAVAILABLE, res.drop_reason);

    ens_stats_t stats;
    ens_simulator_get_stats(&sim, &stats);
    ASSERT_EQ_INT(1, stats.descriptor_exhaustion);
    ASSERT_TRUE(ens_stats_validate_invariant(&stats));
}
