#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define RUN_TEST(test_func) \
    do { \
        printf("Running %s... ", #test_func); \
        int failed_before = g_tests_failed; \
        test_func(); \
        g_tests_run++; \
        if (g_tests_failed == failed_before) { \
            printf("PASSED\n"); \
        } else { \
            printf("FAILED\n"); \
        } \
    } while (0)

#define ASSERT_TRUE(expr) \
    do { \
        if (!(expr)) { \
            fprintf(stderr, "\n  [ASSERT FAILED] %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            g_tests_failed++; \
            return; \
        } \
    } while (0)

#define ASSERT_FALSE(expr) ASSERT_TRUE(!(expr))

#define ASSERT_EQ_INT(expected, actual) \
    do { \
        int _exp = (int)(expected); \
        int _act = (int)(actual); \
        if (_exp != _act) { \
            fprintf(stderr, "\n  [ASSERT FAILED] %s:%d: expected %d, got %d\n", __FILE__, __LINE__, _exp, _act); \
            g_tests_failed++; \
            return; \
        } \
    } while (0)

#define ASSERT_STREQ(expected, actual) \
    do { \
        const char *_exp = (expected); \
        const char *_act = (actual); \
        if (!_exp || !_act || strcmp(_exp, _act) != 0) { \
            fprintf(stderr, "\n  [ASSERT FAILED] %s:%d: expected \"%s\", got \"%s\"\n", __FILE__, __LINE__, _exp ? _exp : "NULL", _act ? _act : "NULL"); \
            g_tests_failed++; \
            return; \
        } \
    } while (0)

#endif /* TEST_FRAMEWORK_H */
