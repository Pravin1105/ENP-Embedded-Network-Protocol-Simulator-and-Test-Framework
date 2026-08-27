#include "ens/classifier.h"
#include "test_framework.h"

void test_classifier_destination(void) {
    ens_mac_addr_t local_mac = {.bytes = {0x02, 0x00, 0x00, 0x00, 0x00, 0x01}};
    ens_mac_addr_t bcast_mac = {.bytes = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}};
    ens_mac_addr_t mcast_mac = {.bytes = {0x01, 0x00, 0x5E, 0x00, 0x00, 0x01}};
    ens_mac_addr_t foreign_mac = {.bytes = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60}};

    ens_dest_class_t dest_class;
    ens_status_t status;
    ens_drop_reason_t drop_reason;

    // Local unicast
    ASSERT_EQ_INT(ENS_OK, ens_classify_destination(&local_mac, &local_mac, true, &dest_class, &status, &drop_reason));
    ASSERT_EQ_INT(ENS_DEST_LOCAL_UNICAST, dest_class);
    ASSERT_EQ_INT(ENS_STATUS_ACCEPTED, status);
    ASSERT_EQ_INT(ENS_DROP_NONE, drop_reason);

    // Broadcast
    ASSERT_EQ_INT(ENS_OK, ens_classify_destination(&bcast_mac, &local_mac, true, &dest_class, &status, &drop_reason));
    ASSERT_EQ_INT(ENS_DEST_BROADCAST, dest_class);
    ASSERT_EQ_INT(ENS_STATUS_ACCEPTED, status);

    // Multicast
    ASSERT_EQ_INT(ENS_OK, ens_classify_destination(&mcast_mac, &local_mac, true, &dest_class, &status, &drop_reason));
    ASSERT_EQ_INT(ENS_DEST_MULTICAST, dest_class);
    ASSERT_EQ_INT(ENS_STATUS_ACCEPTED, status);

    // Foreign unicast (drop = true)
    ASSERT_EQ_INT(ENS_OK, ens_classify_destination(&foreign_mac, &local_mac, true, &dest_class, &status, &drop_reason));
    ASSERT_EQ_INT(ENS_DEST_FOREIGN_UNICAST, dest_class);
    ASSERT_EQ_INT(ENS_STATUS_DROPPED, status);
    ASSERT_EQ_INT(ENS_DROP_FOREIGN_UNICAST, drop_reason);

    // Foreign unicast (drop = false)
    ASSERT_EQ_INT(ENS_OK, ens_classify_destination(&foreign_mac, &local_mac, false, &dest_class, &status, &drop_reason));
    ASSERT_EQ_INT(ENS_DEST_FOREIGN_UNICAST, dest_class);
    ASSERT_EQ_INT(ENS_STATUS_ACCEPTED, status);
    ASSERT_EQ_INT(ENS_DROP_NONE, drop_reason);
}

void test_classifier_ethertype(void) {
    ens_ethertype_class_t eth_class;

    ASSERT_EQ_INT(ENS_OK, ens_classify_ethertype(0x0800, &eth_class));
    ASSERT_EQ_INT(ENS_ETHERTYPE_CLASS_IPV4, eth_class);

    ASSERT_EQ_INT(ENS_OK, ens_classify_ethertype(0x0806, &eth_class));
    ASSERT_EQ_INT(ENS_ETHERTYPE_CLASS_ARP, eth_class);

    ASSERT_EQ_INT(ENS_OK, ens_classify_ethertype(0x86DD, &eth_class));
    ASSERT_EQ_INT(ENS_ETHERTYPE_CLASS_IPV6, eth_class);

    ASSERT_EQ_INT(ENS_OK, ens_classify_ethertype(0x888E, &eth_class));
    ASSERT_EQ_INT(ENS_ETHERTYPE_CLASS_UNKNOWN, eth_class);
}
