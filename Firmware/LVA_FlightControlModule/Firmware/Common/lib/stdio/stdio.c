#include <stdarg.h>

#if defined(FIRMWARE_PLATFORM_HOST)

#define printf firmware_native_printf
#define vprintf firmware_native_vprintf
#define puts firmware_native_puts
#define putchar firmware_native_putchar
#include <stdio.h>
#undef printf
#undef vprintf
#undef puts
#undef putchar

int vprintf(const char *format, va_list arguments)
{
    return vfprintf(stdout, format, arguments);
}

int printf(const char *format, ...)
{
    va_list arguments;
    int result;

    va_start(arguments, format);
    result = vprintf(format, arguments);
    va_end(arguments);

    return result;
}

int puts(const char *string)
{
    if (fputs(string, stdout) == EOF || fputc('\n', stdout) == EOF)
    {
        return EOF;
    }

    return 0;
}

int putchar(int character)
{
    return fputc(character, stdout);
}

#elif defined(FIRMWARE_PLATFORM_STM32)

#include "stdio.h"

int vprintf(const char *format, va_list arguments)
{
    (void)format;
    (void)arguments;
    return EOF;
}

int printf(const char *format, ...)
{
    (void)format;
    return EOF;
}

int puts(const char *string)
{
    (void)string;
    return EOF;
}

int putchar(int character)
{
    (void)character;
    return EOF;
}

#else
#error "A supported firmware platform must be selected"
#endif
