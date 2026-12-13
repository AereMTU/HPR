#ifndef FIRMWARE_STRINGS_H
#define FIRMWARE_STRINGS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

char *strcat(char *destination, const char *source);
char *strchr(const char *string, int character);
int strcmp(const char *left, const char *right);
int strncmp(const char *left, const char *right, size_t count);
char *strcpy(char *destination, const char *source);
size_t strcspn(const char *string, const char *reject);
char *strncat(char *destination, const char *source, size_t count);
char *strncpy(char *destination, const char *source, size_t count);
size_t strspn(const char *string, const char *accept);
char *strpbrk(const char *string, const char *accept);
char *strrchr(const char *string, int character);
char *strstr(const char *string, const char *substring);
char *strtok(char *string, const char *delimiters);
size_t strlen(const char *string);

#ifdef __cplusplus
}
#endif

#endif
