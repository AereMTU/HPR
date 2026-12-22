#ifndef FIRMWARE_TEST_H
#define FIRMWARE_TEST_H

#ifndef SMOKE_TEST
#define SMOKE_TEST 0
#endif

#if defined(FIRMWARE_PLATFORM_HOST)
#include <stdio.h>
#include <stdlib.h>

static inline char is_test_suite(void)
{
   return SMOKE_TEST;
}

static inline void firmware_test_print(const char* text)
{
   fputs(text, stdout);
}

#define FIRMWARE_TEST_ASSERT(expression)                                                           \
   do                                                                                              \
   {                                                                                               \
      if (!(expression))                                                                           \
      {                                                                                            \
         fprintf(stderr, "Test assertion failed: %s (%s:%d)\n", #expression, __FILE__, __LINE__);  \
         abort();                                                                                  \
      }                                                                                            \
   } while (0)
#else
static inline void firmware_test_print(const char* text)
{
   (void)text;
}

static inline char is_test_suite(void)
{
   return 0;
}

#define FIRMWARE_TEST_ASSERT(expression) ((void)0)
#endif

#endif
