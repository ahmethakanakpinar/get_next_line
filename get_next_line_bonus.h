/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:39:04 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/26 23:39:04 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define MAX_FD 1024

typedef struct s_stash
{
	char	*data;
	char	*rest;
	size_t	len;
	size_t	room;
}	t_stash;

char	*get_next_line(int fd);
void	*ft_memcpy(void *dst, const void *src, size_t n);
int		grow_stash(t_stash *stash, size_t size);
void	clear_stash(t_stash *stash);

#endif
