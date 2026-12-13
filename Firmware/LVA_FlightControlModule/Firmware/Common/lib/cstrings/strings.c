#include "strings.h"

#if defined(_MSC_VER) && !defined(__clang__)
#pragma function(strcat, strcmp, strcpy, strlen)
#endif

char *strcat(char *destination, const char *source)
{
    char *result = destination;

    while (*destination != '\0')
    {
        ++destination;
    }

    while ((*destination++ = *source++) != '\0')
    {
    }

    return result;
}

char *strchr(const char *string, int character)
{
    const unsigned char target = (unsigned char)character;

    for (;; ++string)
    {
        if ((unsigned char)*string == target)
        {
            return (char *)string;
        }
        if (*string == '\0')
        {
            return NULL;
        }
    }
}

int strcmp(const char *left, const char *right)
{
    while (*left != '\0' && *left == *right)
    {
        ++left;
        ++right;
    }

    return (unsigned char)*left - (unsigned char)*right;
}

int strncmp(const char *left, const char *right, size_t count)
{
    while (count > 0 && *left != '\0' && *left == *right)
    {
        ++left;
        ++right;
        --count;
    }

    return count == 0 ? 0 : (unsigned char)*left - (unsigned char)*right;
}

char *strcpy(char *destination, const char *source)
{
    char *result = destination;

    while ((*destination++ = *source++) != '\0')
    {
    }

    return result;
}

size_t strcspn(const char *string, const char *reject)
{
    const char *current = string;

    while (*current != '\0' && strchr(reject, *current) == NULL)
    {
        ++current;
    }

    return (size_t)(current - string);
}

char *strncat(char *destination, const char *source, size_t count)
{
    char *result = destination;

    while (*destination != '\0')
    {
        ++destination;
    }

    while (count > 0 && *source != '\0')
    {
        *destination++ = *source++;
        --count;
    }
    *destination = '\0';

    return result;
}

char *strncpy(char *destination, const char *source, size_t count)
{
    char *result = destination;

    while (count > 0 && *source != '\0')
    {
        *destination++ = *source++;
        --count;
    }
    while (count > 0)
    {
        *destination++ = '\0';
        --count;
    }

    return result;
}

size_t strspn(const char *string, const char *accept)
{
    const char *current = string;

    while (*current != '\0' && strchr(accept, *current) != NULL)
    {
        ++current;
    }

    return (size_t)(current - string);
}

char *strpbrk(const char *string, const char *accept)
{
    while (*string != '\0')
    {
        if (strchr(accept, *string) != NULL)
        {
            return (char *)string;
        }
        ++string;
    }

    return NULL;
}

char *strrchr(const char *string, int character)
{
    const char *match = NULL;
    const unsigned char target = (unsigned char)character;

    do
    {
        if ((unsigned char)*string == target)
        {
            match = string;
        }
    } while (*string++ != '\0');

    return (char *)match;
}

char *strstr(const char *string, const char *substring)
{
    if (*substring == '\0')
    {
        return (char *)string;
    }

    for (; *string != '\0'; ++string)
    {
        const char *left = string;
        const char *right = substring;

        while (*right != '\0' && *left == *right)
        {
            ++left;
            ++right;
        }

        if (*right == '\0')
        {
            return (char *)string;
        }
    }

    return NULL;
}

char *strtok(char *string, const char *delimiters)
{
    static char *next_token;
    char *token;

    if (string != NULL)
    {
        next_token = string;
    }
    if (next_token == NULL)
    {
        return NULL;
    }

    next_token += strspn(next_token, delimiters);
    if (*next_token == '\0')
    {
        next_token = NULL;
        return NULL;
    }

    token = next_token;
    next_token += strcspn(next_token, delimiters);
    if (*next_token != '\0')
    {
        *next_token++ = '\0';
    }
    else
    {
        next_token = NULL;
    }

    return token;
}

size_t strlen(const char *string)
{
    const char *end = string;

    while (*end != '\0')
    {
        ++end;
    }

    return (size_t)(end - string);
}
