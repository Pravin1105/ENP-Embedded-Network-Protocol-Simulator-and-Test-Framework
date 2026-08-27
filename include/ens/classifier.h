#ifndef ENS_CLASSIFIER_H
#define ENS_CLASSIFIER_H

#include "ens/result.h"
#include "ens/types.h"

ens_result_t ens_classify_destination(
    const ens_mac_addr_t *dst_mac,
    const ens_mac_addr_t *local_mac,
    bool drop_foreign_unicast,
    ens_dest_class_t *out_class,
    ens_status_t *out_status,
    ens_drop_reason_t *out_drop_reason
);

ens_result_t ens_classify_ethertype(
    uint16_t ethertype,
    ens_ethertype_class_t *out_class
);

#endif /* ENS_CLASSIFIER_H */
