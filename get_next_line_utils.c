#include <stddef.h>

void *ft_memmove(void *dest, const void *src, size_t n)
{
    size_t i;
    size_t j;

    i = 0;
    j = n;
    unsigned char *ptr_dest = (unsigned char *)dest;
    const unsigned char *ptr_src = (const unsigned char *)src;
    if (ptr_dest > ptr_src)
    {
        while (j > 0)
        {
            j--;
            ptr_dest[j] = ptr_src[j];
        }
    }
    else
    {
        i = 0;
        while (i < n)
        {
            ptr_dest[i] = ptr_src[i];
            i++;
        }
    }
    return (dest);
}

void *ft_memchr(const void *s, int c, size_t n)
{
    size_t i;
    const unsigned char *ptr = (const unsigned char *)s;

    i = 0;
    while (i < n)
    {
        if (ptr[i] == (unsigned char)c)
            return ((void *)(ptr + i));
        i++;
    }
    return (NULL);
}

void *ft_memcpy(void *dest, const void *src, size_t n)
{
    size_t i;
    unsigned char *ptr_dest = (unsigned char *)dest;
    const unsigned char *ptr_src = (const unsigned char *)src;

    i = 0;
    while (i < n)
    {
        ptr_dest[i] = ptr_src[i];
        i++;
    }
    return (dest);
}

size_t line_length(char *accumulate)
{
    size_t i;
    i = 0;
    while (accumulate[i] != '\0' && accumulate[i] != '\n')
        i++;
    return (i);
}