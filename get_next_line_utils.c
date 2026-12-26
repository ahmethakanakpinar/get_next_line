/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:46:19 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/26 17:46:19 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str && str[len])
		len++;
	return (len);
}

char	*ft_strchr(const char *str, int c)
{
	if (!str)
		return (NULL);
	while (*str && *str != (char)c)
		str++;
	if (*str == (char)c)
		return ((char *)str);
	return (NULL);
}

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

char	*ft_strjoin(char *stash, const char *buffer)
{
	char	*joined;
	size_t	stash_len;
	size_t	buffer_len;

	stash_len = ft_strlen(stash);
	buffer_len = ft_strlen(buffer);
	joined = malloc(stash_len + buffer_len + 1);
	if (joined)
	{
		ft_memcpy(joined, stash, stash_len);
		ft_memcpy(joined + stash_len, buffer, buffer_len + 1);
	}
	free(stash);
	return (joined);
}
