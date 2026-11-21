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
#define GET_NEXT_LINE_H

#include <unistd.h>
#include <stddef.h>
#include <stdlib.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 42
#endif

char *get_next_line(int fd);

void *ft_memmove(void *dest, const void *src, size_t n);

void *ft_memchr(const void *s, int c, size_t n);

void *ft_memcpy(void *dest, const void *src, size_t n);

int read_store(int fd, char **accumulate, size_t *len_accumulate);

int append_buf(char **accumulate, size_t *len_accumulate, ssize_t buf_len, char *buf);

char *copy_line(char *accumulate, size_t line_len);

int read_fail(char *buf, char **accumulate, size_t *len_accumulate);

char *extract_line(char **accumulate, size_t *len_accumulate);

size_t line_length(char *accumulate);

void update_store(char **accumulate, size_t *len_accumulate, size_t len_line);

#endif
