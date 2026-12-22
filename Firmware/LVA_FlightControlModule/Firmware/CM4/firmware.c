#include "firmware.h"

#include "./drivers/uart/uart.h"
#include "init_periph.h"

/**
 * This is the entry point for our code once the MCU has booted up and run its initial setup
 * sequence.
 */
void firmware_jump()
{
   init_gpio();

   while (1)
   {
   }
}