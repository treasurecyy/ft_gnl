/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 15:41:41 by ycao              #+#    #+#             */
/*   Updated: 2026/11/12 15:41:41 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stddef.h>
# include <stdlib.h>
# define BUFFER_SIZE 42

char	*get_next_line(int fd);

void	*ft_memmove(void *dest, const void *src, size_t n);

void	*ft_memchr(const void *s, int c, size_t n);

void	*ft_memcpy(void *dest, const void *src, size_t n);

size_t	line_length(char *accumulate);

char	*copy_line(char **accumulate, size_t *len_accumulate);

char	*last_line(char **accumulate, size_t *len_accumulate);

int		read_store(char **accumulate, size_t *len_accumulate, ssize_t len_buf, char *buf);

char	*read_fail(char **accumulate, size_t *len_accumulate);

#endif
