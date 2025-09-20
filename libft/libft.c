#include "libft.h"
#include <stdlib.h>
#include <string.h>

// Minimal implementation of ft_bzero
void ft_bzero(void *s, size_t n)
{
    memset(s, 0, n);
}

// Minimal implementation of ft_strncpy
char *ft_strncpy(char *dest, const char *src, size_t n)
{
    size_t i;
    
    i = 0;
    while (i < n && src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    while (i < n)
    {
        dest[i] = '\0';
        i++;
    }
    return (dest);
}

// Minimal implementation of ft_itoa
static void ft_itoa_helper(int num, char *str, int *index)
{
    if (num < 0)
    {
        str[(*index)++] = '-';
        num = -num;
    }
    if (num >= 10)
        ft_itoa_helper(num / 10, str, index);
    str[(*index)++] = (num % 10) + '0';
}

char *ft_itoa(int n)
{
    char *str;
    int index = 0;
    int temp = n;
    int len = 0;
    
    if (n == 0)
        len = 1;
    else
    {
        if (n < 0)
            len++;
        while (temp != 0)
        {
            temp /= 10;
            len++;
        }
    }
    
    str = malloc(len + 1);
    if (!str)
        return (NULL);
    
    if (n < 0)
    {
        str[index++] = '-';
        n = -n;
    }
    
    if (n == 0)
        str[index++] = '0';
    else
        ft_itoa_helper(n, str, &index);
    
    str[index] = '\0';
    return (str);
}

// Minimal implementation of get_next_line
char *ft_strjoin(char const *s1, char const *s2)
{
    char *result;
    size_t len1, len2;
    
    if (!s1 || !s2)
        return (NULL);
    len1 = strlen(s1);
    len2 = strlen(s2);
    result = malloc(len1 + len2 + 1);
    if (!result)
        return (NULL);
    strcpy(result, s1);
    strcat(result, s2);
    return (result);
}

char *ft_strchr(const char *s, int c)
{
    while (*s)
    {
        if (*s == c)
            return ((char *)s);
        s++;
    }
    if (c == '\0')
        return ((char *)s);
    return (NULL);
}

char *ft_strdup(const char *s1)
{
    char *copy;
    size_t len;
    
    len = strlen(s1);
    copy = malloc(len + 1);
    if (!copy)
        return (NULL);
    strcpy(copy, s1);
    return (copy);
}

char *ft_substr(char const *s, unsigned int start, size_t len)
{
    char *result;
    size_t i;
    
    if (!s)
        return (NULL);
    if (start >= strlen(s))
        return (ft_strdup(""));
    if (len > strlen(s) - start)
        len = strlen(s) - start;
    result = malloc(len + 1);
    if (!result)
        return (NULL);
    i = 0;
    while (i < len)
    {
        result[i] = s[start + i];
        i++;
    }
    result[i] = '\0';
    return (result);
}

int get_next_line(int fd, char **line)
{
    static char *buffer = NULL;
    char *temp;
    char *newline_pos;
    ssize_t bytes_read;
    
    if (fd < 0 || !line)
        return (-1);
    
    if (!buffer)
        buffer = malloc(1);
    if (!buffer)
        return (-1);
    
    while ((newline_pos = ft_strchr(buffer, '\n')) == NULL)
    {
        temp = malloc(1024);
        if (!temp)
            return (-1);
        
        bytes_read = read(fd, temp, 1023);
        if (bytes_read <= 0)
        {
            free(temp);
            if (bytes_read == 0)
            {
                *line = ft_strdup(buffer);
                free(buffer);
                buffer = NULL;
                return (0);
            }
            return (-1);
        }
        temp[bytes_read] = '\0';
        buffer = ft_strjoin(buffer, temp);
        free(temp);
        if (!buffer)
            return (-1);
    }
    
    *line = ft_substr(buffer, 0, newline_pos - buffer);
    temp = ft_strdup(newline_pos + 1);
    free(buffer);
    buffer = temp;
    
    return (1);
}
