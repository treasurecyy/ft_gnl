#include "get_next_line.h"

char *get_next_line(int fd)
{
	static char *accumulate;
	static size_t len_accumulate;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (read_store(fd, &accumulate, &len_accumulate) < 0)
		return (NULL);
	else
		return (extract_line(&accumulate, &len_accumulate));
}

int read_store(int fd, char **accumulate, size_t *len_accumulate)
{
	char buf[BUFFER_SIZE];
	ssize_t buf_len;

	while (*accumulate == NULL || !ft_memchr(*accumulate, '\n', *len_accumulate))
	{
		buf_len = read(fd, buf, BUFFER_SIZE);
		if (buf_len < 0)
			return (read_fail(accumulate, len_accumulate));
		else if (buf_len == 0)
			return (0);
		else if (append_buf(accumulate, len_accumulate, buf_len, buf) < 0)
			return (-1);
	}
	return (1);
}

int append_buf(char **accumulate, size_t *len_accumulate, ssize_t buf_len, char *buf)
{
	char *accumulate_new;

	accumulate_new = malloc(sizeof(char) * (*len_accumulate + buf_len + 1));
	if (!accumulate_new)
		return (read_fail(accumulate, len_accumulate));
	if (*accumulate != NULL)
		ft_memcpy(accumulate_new, *accumulate, *len_accumulate);
	ft_memcpy(accumulate_new + *len_accumulate, buf, buf_len);
	accumulate_new[*len_accumulate + buf_len] = '\0';
	free(*accumulate);
	*accumulate = accumulate_new;
	*len_accumulate += buf_len;
	return (1);
}

char *copy_line(char *accumulate, size_t line_len)
{
	char *line;

	line = malloc(sizeof(char) * (line_len + 1));
	if (!line)
		return (NULL);
	ft_memcpy(line, accumulate, line_len);
	line[line_len] = '\0';
	return (line);
}

int read_fail(char **accumulate, size_t *len_accumulate)
{
	free(*accumulate);
	*accumulate = NULL;
	*len_accumulate = 0;
	return (-1);
}

char *extract_line(char **accumulate, size_t *len_accumulate)
{
	char *line;
	size_t len_line;

	if (!*accumulate || *len_accumulate == 0)
	{
		free(*accumulate);
		*accumulate = NULL;
		*len_accumulate = 0;
		return (NULL);
	}
	len_line = line_length(*accumulate);
	line = copy_line(*accumulate, len_line);
	if (!line)
		return (NULL);
	if (ft_memchr(*accumulate, '\n', *len_accumulate))
		update_store(accumulate, len_accumulate, len_line);
	else
	{
		free(*accumulate);
		*accumulate = NULL;
		*len_accumulate = 0;
	}
	return (line);
}

size_t line_length(char *accumulate)
{
	size_t i;

	i = 0;
	while (accumulate[i] != '\0' && accumulate[i] != '\n')
		i++;
	if (accumulate[i] == '\n')
		i++;
	return (i);
}

void update_store(char **accumulate, size_t *len_accumulate, size_t len_line)
{
	size_t len_remaining;

	len_remaining = *len_accumulate - len_line;
	ft_memmove(*accumulate, *accumulate + len_line, len_remaining);
	(*accumulate)[len_remaining] = '\0';
	*len_accumulate = len_remaining;
}