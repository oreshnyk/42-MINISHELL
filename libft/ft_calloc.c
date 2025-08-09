/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/03 13:13:05 by olreshet          #+#    #+#             */
/*   Updated: 2024/07/10 12:30:38 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	char	*str;
	size_t	total_size;

	if (nmemb == 0 || size == 0)
		total_size = 1;
	else
		total_size = nmemb * size;
	str = (char *)malloc(total_size);
	if (!str)
		return (NULL);
	ft_memset(str, 0, total_size);
	return ((void *)str);
}
