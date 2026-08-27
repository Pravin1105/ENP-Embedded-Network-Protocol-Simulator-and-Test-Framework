#ifndef ENS_ERROR_H
#define ENS_ERROR_H

#include "ens/result.h"

const char *ens_result_to_string(ens_result_t result);
const char *ens_drop_reason_to_string(ens_drop_reason_t reason);
const char *ens_status_to_string(ens_status_t status);
const char *ens_dest_class_to_string(ens_dest_class_t dest_class);
const char *ens_ethertype_class_to_string(ens_ethertype_class_t ethertype_class);

#endif /* ENS_ERROR_H */
