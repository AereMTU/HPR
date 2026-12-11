#ifndef FIRMWARE_TEST_H
#define FIRMWARE_TEST_H

#if defined(FIRMWARE_PLATFORM_HOST)
#include <stdio.h>
#include <stdlib.h>

static inline void firmware_test_print(const char *text)
{
    fputs(text, stdout);
}

#define FIRMWARE_TEST_ASSERT(expression)                                      \
    do                                                                        \
    {                                                                         \
        if (!(expression))                                                    \
        {                                                                     \
            fprintf(stderr, "Test assertion failed: %s (%s:%d)\n",            \
                    #expression, __FILE__, __LINE__);                         \
            abort();                                                          \
        }                                                                     \
    } while (0)
#else
static inline void firmware_test_print(const char *text)
{
    (void)text;
}

#define FIRMWARE_TEST_ASSERT(expression) ((void)0)
#endif

#endif
