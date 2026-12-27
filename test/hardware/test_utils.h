#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <stdio.h>
#include "unity.h"

#define TEST_ASSERT_EQUAL_INDEXED(EXPECTED, ACTUAL, INDEX) \
    do                                                     \
    {                                                      \
        char msg_[48];                                     \
        snprintf(msg_, sizeof(msg_),                       \
                 "Iteration: %lu",                         \
                 (unsigned long)(INDEX));                  \
        TEST_ASSERT_EQUAL_MESSAGE(EXPECTED, ACTUAL, msg_); \
    } while (0)

#endif /* TEST_UTILS_H */
