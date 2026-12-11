#include "../gpio.h"

/**
 * ========================= GPIO DRIVER =========================
 *
 *    This is the host GPIO driver. Currently it does nothing.
 *    The intention is that we can run GPIO functions on
 *    a system that does have GPIO and it doesn't crash.
 *    For testing purposes.
 *
 *    Nathan
 *
 * ===============================================================
 */

int test_function(void)
{
   return 2;
}