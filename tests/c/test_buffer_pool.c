#include "ens/buffer_pool.h"
#include "test_framework.h"

void test_buffer_pool_operations(void) {
    ens_buffer_pool_t pool;
    ASSERT_EQ_INT(ENS_OK, ens_buffer_pool_init(&pool, 4, 1518));
    ASSERT_EQ_INT(4, ens_buffer_pool_available_count(&pool));

    size_t indices[4];
    uint8_t *ptrs[4];

    for (size_t i = 0; i < 4; i++) {
        ASSERT_EQ_INT(ENS_OK, ens_buffer_pool_acquire(&pool, &indices[i], &ptrs[i]));
        ASSERT_TRUE(ptrs[i] != NULL);
    }

    ASSERT_EQ_INT(0, ens_buffer_pool_available_count(&pool));

    // Exhaustion check
    size_t extra_idx;
    uint8_t *extra_ptr;
    ASSERT_EQ_INT(ENS_ERR_BUFFER_UNAVAILABLE, ens_buffer_pool_acquire(&pool, &extra_idx, &extra_ptr));

    // Double-release / invalid release check
    ASSERT_EQ_INT(ENS_OK, ens_buffer_pool_release(&pool, indices[0]));
    ASSERT_EQ_INT(ENS_ERR_INVALID_STATE, ens_buffer_pool_release(&pool, indices[0]));

    ASSERT_EQ_INT(1, ens_buffer_pool_available_count(&pool));

    // Re-acquire after release
    ASSERT_EQ_INT(ENS_OK, ens_buffer_pool_acquire(&pool, &extra_idx, &extra_ptr));
    ASSERT_EQ_INT(indices[0], extra_idx);
}
