#include "firmware.h"

void firmware_init(void)
{
}

void firmware_step(void)
{
}

void firmware_run(void)
{
    firmware_init();

    while (1)
    {
        firmware_step();
    }
}
