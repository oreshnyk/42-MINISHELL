/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/03 12:52:20 by olreshet          #+#    #+#             */
/*   Updated: 2024/07/10 21:16:52 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	dst_len;
	size_t	src_len;
	size_t	i;

	dst_len = ft_strlen(dst);
	src_len = ft_strlen(src);
	i = 0;
	if (dst_len >= size)
		src_len += size;
	else
		src_len += dst_len;
	while (src[i] != '\0' && dst_len + 1 < size)
		dst[dst_len++] = src[i++];
	dst[dst_len] = '\0';
	return (src_len);
}
/*
size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	j;
	size_t	lendst;
	size_t	lensrc;

	lensrc = ft_strlen(src);
	lendst = ft_strlen(dst);
	j = 0;
	if (lendst >= size)
		lensrc += size;
	else
		lensrc += lendst;
	while (lendst + 1 < size && src[j] != '\0')
	{
		dst[lendst] = src[j];
		j++;
		lendst++;
	}
	dst[lendst] = '\0';
	return (lensrc);
}*/
