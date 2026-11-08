
#include "get_next_line.h"

void *ft_memmove(void *dest, const void *src, size_t n);
void *ft_memchr(const void *s, int c, size_t n);
void *ft_memcpy(void *dest, const void *src, size_t n);
size_t line_length(char *accumulate);

char *get_next_line(int fd)
{
    ssize_t len_buf;
    char buf[BUFFER_SIZE + 1];
    static char *accumulate;
    char *accumulate_new;
    static size_t len_accumulate;
    char *line;
    size_t line_len;
    size_t remaining_length;

    // when it's the first call or there isn't \n int accumulate, add more buf
    while (accumulate == NULL || !ft_memchr(accumulate, '\n', len_accumulate))
    {
        len_buf = read(fd, buf, BUFFER_SIZE);
        if (len_buf > 0)
        {
            buf[len_buf] = '\0';
            accumulate_new = malloc(len_accumulate + len_buf + 1); // add \0 at the end
            ft_memcpy(accumulate_new, accumulate, len_accumulate);
            ft_memcpy(accumulate_new + len_accumulate, buf, len_buf);
            accumulate_new[len_accumulate + len_buf] = '\0';
            free(accumulate);
            accumulate = accumulate_new;
            len_accumulate = len_accumulate + len_buf;
        }
        else if (len_buf == 0)
            break;
        else
        {
            free(accumulate);
            accumulate = NULL;
            return (NULL);
        }
    }
    // when there is \n in accumulate, copy all the content before \n to a block of new mem to return
    // delate everything before \n, so that there is only content after \n left in accumulate
    if (ft_memchr(accumulate, '\n', len_accumulate))
    {
        line_len = line_length(accumulate) + 1; // count everything before \n and \n
        line = malloc(line_len + 1);            // count \0
        ft_memcpy(line, accumulate, line_len);  // copy everything in accumulate before \n to line, include \n
        line[line_len] = '\0';                  // add \0 at the end of line
        remaining_length = len_accumulate - line_len;
        ft_memmove(accumulate, accumulate + line_len, remaining_length); // after \n
        accumulate[remaining_length] = '\0';
        len_accumulate = remaining_length;
    }
    // the last line which is not ended with \n
    else if (accumulate != NULL && len_accumulate > 0 && !ft_memchr(accumulate, '\n', len_accumulate))
    {
        line_len = len_accumulate;             // the remaining content is the last line
        line = malloc(line_len + 1);           // count \0
        ft_memcpy(line, accumulate, line_len); // copy everything in accumulate to line
        line[line_len] = '\0';                 // add \0 at the end of line
        free(accumulate);
        accumulate = NULL;
        len_accumulate = 0;
    }
    // finish the whole file
    else
        line = NULL;
    return (line);
}