#include "ens/error.h"
#include "ens/result.h"
#include "test_framework.h"

void test_result_string_conversions(void) {
    ASSERT_STREQ("OK", ens_result_to_string(ENS_OK));
    ASSERT_STREQ("INVALID_ARGUMENT", ens_result_to_string(ENS_ERR_INVALID_ARGUMENT));
    ASSERT_STREQ("DESCRIPTOR_UNAVAILABLE", ens_result_to_string(ENS_ERR_DESCRIPTOR_UNAVAILABLE));

    ASSERT_STREQ("NONE", ens_drop_reason_to_string(ENS_DROP_NONE));
    ASSERT_STREQ("FRAME_TOO_SHORT", ens_drop_reason_to_string(ENS_DROP_FRAME_TOO_SHORT));
    ASSERT_STREQ("FOREIGN_UNICAST", ens_drop_reason_to_string(ENS_DROP_FOREIGN_UNICAST));

    ASSERT_STREQ("ACCEPTED", ens_status_to_string(ENS_STATUS_ACCEPTED));
    ASSERT_STREQ("DROPPED", ens_status_to_string(ENS_STATUS_DROPPED));

    ASSERT_STREQ("LOCAL_UNICAST", ens_dest_class_to_string(ENS_DEST_LOCAL_UNICAST));
    ASSERT_STREQ("BROADCAST", ens_dest_class_to_string(ENS_DEST_BROADCAST));

    ASSERT_STREQ("IPV4", ens_ethertype_class_to_string(ENS_ETHERTYPE_CLASS_IPV4));
    ASSERT_STREQ("ARP", ens_ethertype_class_to_string(ENS_ETHERTYPE_CLASS_ARP));
}
