#ifndef FIRMWARE_TEST_H
#define FIRMWARE_TEST_H

#if defined(FIRMWARE_PLATFORM_HOST)
#include <stdio.h>
#include <stdlib.h>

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

#define FIRMWARE_TEST_ASSERT(expression) ((void)0)
#endif

#endif
