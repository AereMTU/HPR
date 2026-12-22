#include "../uart.h"

#include "stdio.h"

int uart_puts(const char* str, int str_len)
{
   int written = printf("%.*s\n", str_len, str);
   return written;
}

int uart_putc(char c)
{
   int written = printf("%c\n", c);
   if (written < 1)
   {
      return -1;
   }
   return 1;
}