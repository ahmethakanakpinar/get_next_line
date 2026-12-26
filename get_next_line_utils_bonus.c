/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:39:04 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/26 23:39:04 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		((unsigned char *)dst)[i] = ((const unsigned char *)src)[i];
		i++;
	}
	return (dst);
}

int	grow_stash(t_stash *stash, size_t size)
{
	char	*bigger;

	if (stash->room >= size)
		return (1);
	bigger = malloc(stash->len * 2 + size);
	if (!bigger)
		return (0);
	ft_memcpy(bigger, stash->rest, stash->len);
	free(stash->data);
	stash->data = bigger;
	stash->rest = bigger;
	stash->room = stash->len + size;
	return (1);
}

void	clear_stash(t_stash *stash)
{
	free(stash->data);
	stash->data = NULL;
	stash->rest = NULL;
	stash->len = 0;
	stash->room = 0;
}
