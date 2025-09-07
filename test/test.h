#ifndef CN_TEST_H
#define CN_TEST_H

#define ASSERT(cond, msg) do { \
    if (!(cond)) { \
        fprintf(stdout, " FAILED\n@%s:%d: %s\n", __FILE__, __LINE__, msg); \
        return 1; \
    } \
} while (0)

#define RUN_TEST(test_fn, total, failed) do { \
    printf("Running ~ %s...", #test_fn); \
    total++; \
    setup(); \
    if (test_fn() == 0) { \
        printf(" OK\n"); \
    } else { \
        failed++; \
    } \
    teardown(); \
} while (0)

#endif /* CN_TEST_H */

