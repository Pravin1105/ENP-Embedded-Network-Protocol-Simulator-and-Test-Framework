#include "ens/statistics.h"
#include "test_framework.h"

void test_statistics_tracking_and_invariants(void) {
    ens_stats_t stats;
    ASSERT_EQ_INT(ENS_OK, ens_stats_init(&stats));

    stats.frames_injected = 10;
    ASSERT_EQ_INT(ENS_OK, ens_stats_update(&stats, ENS_STATUS_ACCEPTED, ENS_DROP_NONE, ENS_DEST_LOCAL_UNICAST, ENS_ETHERTYPE_CLASS_IPV4));
    ASSERT_EQ_INT(ENS_OK, ens_stats_update(&stats, ENS_STATUS_ACCEPTED, ENS_DROP_NONE, ENS_DEST_BROADCAST, ENS_ETHERTYPE_CLASS_ARP));
    ASSERT_EQ_INT(ENS_OK, ens_stats_update(&stats, ENS_STATUS_DROPPED, ENS_DROP_FOREIGN_UNICAST, ENS_DEST_FOREIGN_UNICAST, ENS_ETHERTYPE_CLASS_IPV4));

    ASSERT_EQ_INT(2, stats.frames_accepted);
    ASSERT_EQ_INT(1, stats.frames_dropped);
    ASSERT_EQ_INT(1, stats.frames_foreign_unicast);

    stats.frames_injected = 3;
    ASSERT_TRUE(ens_stats_validate_invariant(&stats));

    stats.frames_injected = 4; // Invariant break test
    ASSERT_FALSE(ens_stats_validate_invariant(&stats));
}
