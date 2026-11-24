/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 14:26:04 by ycao              #+#    #+#             */
/*   Updated: 2026/11/24 14:26:04 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char		*accumulate;
	static size_t	len_accumulate;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (read_store(fd, &accumulate, &len_accumulate) < 0)
		return (NULL);
	else
		return (extract_line(&accumulate, &len_accumulate));
}

int	read_store(int fd, char **accumulate, size_t *len_accumulate)
{
	char	*buf;
	ssize_t	buf_len;

	buf = malloc(BUFFER_SIZE > 0 ? BUFFER_SIZE : 1);
	if (!buf)
		return (-1);
	while (*accumulate == NULL || !ft_memchr(*accumulate,
			'\n', *len_accumulate))
	{
		buf_len = read(fd, buf, BUFFER_SIZE);
		if (buf_len < 0)
		{
			free(buf);
			return (read_fail(accumulate, len_accumulate));
		}
		else if (buf_len == 0)
		{
			free(buf);
			return (0);
		}
		else if (append_buf(accumulate, len_accumulate, buf_len, buf) < 0)
			return (-1);
	}
	free(buf);
	return (1);
}

int	append_buf(char **accumulate, size_t *len_accumulate,
				ssize_t buf_len, char *buf)
{
	char	*accumulate_new;

	accumulate_new = malloc(sizeof(char) * (*len_accumulate + buf_len + 1));
	if (!accumulate_new)
	{
		free(buf);
		return (read_fail(accumulate, len_accumulate));
	}
	if (*accumulate != NULL)
		ft_memcpy(accumulate_new, *accumulate, *len_accumulate);
	ft_memcpy(accumulate_new + *len_accumulate, buf, buf_len);
	accumulate_new[*len_accumulate + buf_len] = '\0';
	free(*accumulate);
	*accumulate = accumulate_new;
	*len_accumulate += buf_len;
	return (1);
}

char	*extract_line(char **accumulate, size_t *len_accumulate)
{
	char	*line;
	size_t	len_line;
	size_t	len_remaining;

	if (!*accumulate || *len_accumulate == 0)
	{
		read_fail(accumulate, len_accumulate);
		return (NULL);
	}
	len_line = line_length(*accumulate);
	line = copy_line(*accumulate, len_line);
	if (!line)
		return (NULL);
	if (ft_memchr(*accumulate, '\n', *len_accumulate))
	{
		len_remaining = *len_accumulate - len_line;
		ft_memmove(*accumulate, *accumulate + len_line, len_remaining);
		(*accumulate)[len_remaining] = '\0';
		*len_accumulate = len_remaining;
	}
	else
		read_fail(accumulate, len_accumulate);
	return (line);
}

int	read_fail(char **accumulate, size_t *len_accumulate)
{
	free(*accumulate);
	*accumulate = NULL;
	*len_accumulate = 0;
	return (-1);
}

#include <fcntl.h>  // open()
#include <unistd.h> // read(), close()
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
    {
        printf("filed\n");
        return (1);
    }

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return (0);
}
/*#include <stdio.h>
int main(void)
{
    char *line;

    while ((line = get_next_line(0)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    return (0);
}*/