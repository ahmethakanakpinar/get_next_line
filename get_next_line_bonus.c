/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:39:04 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/26 23:39:04 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static ssize_t	fill_stash(int fd, t_stash *stash, size_t size)
{
	ssize_t	bytes;

	if (!grow_stash(stash, size))
		return (-1);
	bytes = read(fd, stash->rest + stash->len, size);
	if (bytes > 0)
	{
		stash->len += bytes;
		stash->room -= bytes;
	}
	return (bytes);
}

static ssize_t	find_line(int fd, t_stash *stash)
{
	size_t	len;
	ssize_t	bytes;

	len = 0;
	bytes = read(fd, stash->rest, 0);
	while (bytes >= 0)
	{
		while (len < stash->len && stash->rest[len] != '\n')
			len++;
		if (len < stash->len)
			return (len + 1);
		bytes = fill_stash(fd, stash, BUFFER_SIZE);
		if (bytes == 0)
			return (len);
	}
	return (-1);
}

static char	*extract_line(t_stash *stash, size_t len)
{
	char	*line;

	line = malloc(len + 1);
	if (!line)
		return (NULL);
	ft_memcpy(line, stash->rest, len);
	line[len] = '\0';
	stash->rest += len;
	stash->len -= len;
	return (line);
}

char	*get_next_line(int fd)
{
	static t_stash	stash[MAX_FD];
	char			*line;
	ssize_t			len;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	len = find_line(fd, &stash[fd]);
	if (len > 0)
		line = extract_line(&stash[fd], len);
	if (!line || !stash[fd].len)
		clear_stash(&stash[fd]);
	return (line);
}
