/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/03 13:14:29 by olreshet          #+#    #+#             */
/*   Updated: 2024/07/04 17:34:29 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	get_num_len(int n)
{
	int	len;

	len = 0;
	if (n <= 0)
		len++;
	while (n)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static char	*handle_min_int(void)
{
	return (ft_strdup("-2147483648"));
}

char	*ft_itoa(int n)
{
	int		num;
	int		len;
	char	*string;

	if (n == -2147483648)
		return (handle_min_int());
	len = get_num_len(n);
	string = (char *)malloc(sizeof(char) * (len + 1));
	if (!string)
		return (NULL);
	string[len] = '\0';
	if (n == 0)
		string[0] = '0';
	if (n < 0)
		num = -n;
	else
		num = n;
	if (n < 0)
		string[0] = '-';
	while (num)
	{
		string[--len] = num % 10 + '0';
		num /= 10;
	}
	return (string);
}
