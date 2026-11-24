/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 15:41:41 by ycao              #+#    #+#             */
/*   Updated: 2026/11/24 14:26:13 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t				i;
	const unsigned char	*ptr;

	ptr = (const unsigned char *)s;
	i = 0;
	while (i < n)
	{
		if (ptr[i] == (unsigned char)c)
			return ((void *)(ptr + i));
		i++;
	}
	return (NULL);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t				i;
	unsigned char		*ptr_dest;
	const unsigned char	*ptr_src;

	i = 0;
	ptr_dest = (unsigned char *)dest;
	ptr_src = (const unsigned char *)src;
	while (i < n)
	{
		ptr_dest[i] = ptr_src[i];
		i++;
	}
	return (dest);
}

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t				j;
	unsigned char		*ptr_dest;
	const unsigned char	*ptr_src;

	j = n;
	ptr_src = (const unsigned char *)src;
	ptr_dest = (unsigned char *)dest;
	if (ptr_dest > ptr_src)
	{
		while (j > 0)
		{
			j--;
			ptr_dest[j] = ptr_src[j];
		}
	}
	else
		ft_memcpy(ptr_dest, ptr_src, n);
	return (dest);
}

size_t	line_length(char *accumulate)
{
	size_t	i;

	i = 0;
	while (accumulate[i] != '\0' && accumulate[i] != '\n')
		i++;
	if (accumulate[i] == '\n')
		i++;
	return (i);
}

char	*copy_line(char *accumulate, size_t line_len)
{
	char	*line;

	line = malloc(sizeof(char) * (line_len + 1));
	if (!line)
		return (NULL);
	ft_memcpy(line, accumulate, line_len);
	line[line_len] = '\0';
	return (line);
}
