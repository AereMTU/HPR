#include "firmware.h"

int main(void)
{
    firmware_init();

    for (unsigned int step = 0; step < 3; ++step)
    {
        firmware_step();
    }

    return 0;
}
