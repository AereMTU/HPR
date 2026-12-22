#include "firmware.h"

#include <stdio.h>

int main(void)
{
    puts("Host firmware initialized. Press Enter to exit.");
    fflush(stdout);

    firmware_jump();

    /* MCU firmware normally remains active after initialization. Keep this
       terminal runner interactive without busy-spinning on the host CPU. */
    (void)getchar();
    return 0;
}
