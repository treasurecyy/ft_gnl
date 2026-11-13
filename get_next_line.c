#include "get_next_line.h"

char	*get_next_line(int fd)
{
	ssize_t			len_buf;
	char			buf[BUFFER_SIZE + 1];
	static char		*accumulate;
	static size_t	len_accumulate;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return(read_fail(&accumulate, &len_accumulate));
	while (accumulate == NULL || !ft_memchr(accumulate, '\n', len_accumulate))
	{
		len_buf = read(fd, buf, BUFFER_SIZE);
		if (len_buf > 0)
		{
			buf[len_buf] = '\0';
			if(!read_store(&accumulate, &len_accumulate, len_buf, buf))
				return (read_fail(&accumulate, &len_accumulate));
		}
			else if (len_buf == 0)
			break ;
		else
			return(read_fail(&accumulate, &len_accumulate));
	}
	if (accumulate != NULL && ft_memchr(accumulate, '\n', len_accumulate))
		return (copy_line(&accumulate, &len_accumulate));
	if (accumulate != NULL && len_accumulate > 0 && !ft_memchr(accumulate, '\n', len_accumulate))
		return (last_line(&accumulate, &len_accumulate));
	return (NULL);
}

char	*copy_line(char **accumulate, size_t *len_accumulate)
{
	char *line; 
	size_t line_len;
	size_t remaining_length;

	line_len = line_length(*accumulate) + 1; // count everything before \n and \n
	line = malloc(line_len + 1);
	if(!line)
		return(NULL);           
	ft_memcpy(line, *accumulate, line_len);  // copy everything in accumulate before \n to line, include \n
	line[line_len] = '\0';                  // add \0 at the end of line
	remaining_length = *len_accumulate - line_len;
	if(remaining_length > 0)
	{
		ft_memmove(*accumulate, *accumulate + line_len, remaining_length); // after \n
		accumulate[remaining_length] = '\0';
	}
	else
	{
		free(*accumulate);
		*accumulate = NULL;
	}
	*len_accumulate = remaining_length;
	return(line);
}

char	*last_line(char **accumulate, size_t *len_accumulate)
{
	char *line; 
	size_t line_len;

	line_len = *len_accumulate;             // the remaining content is the last line
	line = malloc(line_len + 1);
	if(!line)
		return(NULL);             
	ft_memcpy(line, *accumulate, line_len); // copy everything in accumulate to line
	line[line_len] = '\0';                 // add \0 at the end of line
	free(*accumulate);
	*accumulate = NULL;
	*len_accumulate = 0;
	return(line);
}

int	read_store(char **accumulate, size_t *len_accumulate, ssize_t len_buf, char *buf)
{
	char	*accumulate_new;

	accumulate_new = malloc(*len_accumulate + len_buf + 1); // add \0 at the end
	if (!accumulate_new)
		return(0);
	if (accumulate_new != NULL)
		ft_memcpy(accumulate_new, accumulate, *len_accumulate);
	ft_memcpy(accumulate_new + *len_accumulate, buf, len_buf);
	accumulate_new[*len_accumulate + len_buf] = '\0';
	free(*accumulate);
	*accumulate = accumulate_new;
	*len_accumulate = *len_accumulate + len_buf;
	return (1);
}

char	*read_fail(char **accumulate, size_t *len_accumulate)
{
	free(*accumulate);
	*accumulate = NULL;
	*len_accumulate = 0;
	return (NULL);
}