/**
 * Replacement for the stdio library. Implement IO functions as you wish.
 *
 * IMPORTANT!
 * Do not use operating system functions here without compiler directives!
 * Host builds use the platform stdio library. MCU output remains a stub
 * until a UART backend is available; the print functions return EOF.
 *
 * When implementing, please try to follow standard function and argument naming.
 *
 * Nathan
 */
#ifndef FIRMWARE_STDIO_H
#define FIRMWARE_STDIO_H

#include <stdarg.h>

#ifndef EOF
#define EOF (-1)
#endif

int printf(const char* format, ...);
int vprintf(const char* format, va_list arguments);
int puts(const char* string);
int putchar(int character);

#endif
