#include <stdio.h>
#include <stdlib.h>
#include "test_framework.h"

int g_tests_run = 0;
int g_tests_failed = 0;

// Forward declarations of test suites
void test_config_init_default(void);
void test_config_validate_valid(void);
void test_config_validate_invalid(void);
void test_result_string_conversions(void);
void test_frame_init_and_validation(void);
void test_ethernet_parse_valid(void);
void test_ethernet_parse_short(void);
void test_ethernet_parse_null(void);
void test_descriptor_state_transitions(void);
void test_ring_operations_and_exhaustion(void);
void test_buffer_pool_operations(void);
void test_classifier_destination(void);
void test_classifier_ethertype(void);
void test_statistics_tracking_and_invariants(void);
void test_simulator_full_receive_pipeline(void);
void test_simulator_short_and_foreign_frames(void);
void test_simulator_resource_exhaustion(void);
void test_queue_push_pop_fifo(void);
void test_simulator_queue_overflow(void);

int main(void) {
    printf("=== ENP C Unit Test Suite ===\n\n");

    RUN_TEST(test_config_init_default);
    RUN_TEST(test_config_validate_valid);
    RUN_TEST(test_config_validate_invalid);
    RUN_TEST(test_result_string_conversions);
    RUN_TEST(test_frame_init_and_validation);
    RUN_TEST(test_ethernet_parse_valid);
    RUN_TEST(test_ethernet_parse_short);
    RUN_TEST(test_ethernet_parse_null);
    RUN_TEST(test_descriptor_state_transitions);
    RUN_TEST(test_ring_operations_and_exhaustion);
    RUN_TEST(test_buffer_pool_operations);
    RUN_TEST(test_classifier_destination);
    RUN_TEST(test_classifier_ethertype);
    RUN_TEST(test_statistics_tracking_and_invariants);
    RUN_TEST(test_simulator_full_receive_pipeline);
    RUN_TEST(test_simulator_short_and_foreign_frames);
    RUN_TEST(test_simulator_resource_exhaustion);
    RUN_TEST(test_queue_push_pop_fifo);
    RUN_TEST(test_simulator_queue_overflow);

    printf("\n-------------------------------\n");
    printf("Tests run: %d | Passed: %d | Failed: %d\n",
           g_tests_run, g_tests_run - g_tests_failed, g_tests_failed);

    if (g_tests_failed > 0) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
