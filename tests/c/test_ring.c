#include "ens/descriptor.h"
#include "ens/ring.h"
#include "test_framework.h"

void test_descriptor_state_transitions(void) {
    ens_descriptor_t desc;
    ASSERT_EQ_INT(ENS_OK, ens_descriptor_init(&desc, 0));
    ASSERT_EQ_INT(ENS_DESC_AVAILABLE, desc.state);

    // Invalid transition from AVAILABLE to PROCESSING
    ASSERT_EQ_INT(ENS_ERR_INVALID_STATE, ens_descriptor_transition(&desc, ENS_DESC_PROCESSING));

    // Valid lifecycle
    ASSERT_EQ_INT(ENS_OK, ens_descriptor_transition(&desc, ENS_DESC_HARDWARE_OWNED));
    ASSERT_EQ_INT(ENS_DESC_HARDWARE_OWNED, desc.state);

    ASSERT_EQ_INT(ENS_OK, ens_descriptor_transition(&desc, ENS_DESC_SOFTWARE_OWNED));
    ASSERT_EQ_INT(ENS_DESC_SOFTWARE_OWNED, desc.state);

    ASSERT_EQ_INT(ENS_OK, ens_descriptor_transition(&desc, ENS_DESC_PROCESSING));
    ASSERT_EQ_INT(ENS_DESC_PROCESSING, desc.state);

    ASSERT_EQ_INT(ENS_OK, ens_descriptor_transition(&desc, ENS_DESC_AVAILABLE));
    ASSERT_EQ_INT(ENS_DESC_AVAILABLE, desc.state);
}

void test_ring_operations_and_exhaustion(void) {
    ens_ring_t ring;
    ASSERT_EQ_INT(ENS_OK, ens_ring_init(&ring, 4));
    ASSERT_EQ_INT(4, ens_ring_available_count(&ring));

    ens_descriptor_t *descs[4];
    for (size_t i = 0; i < 4; i++) {
        ASSERT_EQ_INT(ENS_OK, ens_ring_acquire(&ring, &descs[i]));
        ASSERT_EQ_INT(ENS_DESC_HARDWARE_OWNED, descs[i]->state);
    }
    ASSERT_EQ_INT(0, ens_ring_available_count(&ring));

    // Descriptor exhaustion check
    ens_descriptor_t *extra = NULL;
    ASSERT_EQ_INT(ENS_ERR_DESCRIPTOR_UNAVAILABLE, ens_ring_acquire(&ring, &extra));

    // Process and release descriptor 0
    ASSERT_EQ_INT(ENS_OK, ens_descriptor_transition(descs[0], ENS_DESC_SOFTWARE_OWNED));
    ASSERT_EQ_INT(ENS_OK, ens_descriptor_transition(descs[0], ENS_DESC_PROCESSING));
    ASSERT_EQ_INT(ENS_OK, ens_ring_release(&ring, descs[0]));
    ASSERT_EQ_INT(1, ens_ring_available_count(&ring));

    // Acquire new descriptor (wraparound verification)
    ens_descriptor_t *new_desc = NULL;
    ASSERT_EQ_INT(ENS_OK, ens_ring_acquire(&ring, &new_desc));
    ASSERT_EQ_INT(0, new_desc->index); // Wraparound hit index 0 again
}
