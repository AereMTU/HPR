#include "firmware.h"
#include "lib/cstrings/strings.h"
#include "test/test.h"
#include <stdio.h>

int main(void)
{
   char buffer[16];

   FIRMWARE_TEST_ASSERT(strlen("flight") == 6U);
   FIRMWARE_TEST_ASSERT(strcmp("same", "same") == 0);
   FIRMWARE_TEST_ASSERT(strncmp("same", "sand", 2U) == 0);
   FIRMWARE_TEST_ASSERT(printf("%s", "stdio") == 5);

   strcpy(buffer, "red");
   strncat(buffer, "wood", 2U);
   FIRMWARE_TEST_ASSERT(strcmp(buffer, "redwo") == 0);
   FIRMWARE_TEST_ASSERT(strstr(buffer, "wo") == buffer + 3);

   firmware_jump();

   return 0;
}
