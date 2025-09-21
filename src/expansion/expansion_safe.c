/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_safe.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frubio-i <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 20:42:03 by frubio-i          #+#    #+#             */
/*   Updated: 2025/09/21 20:43:26 by frubio-i         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*expand_env_var(const char *var_name)
{
	char	*value;

	if (!var_name || !var_name[0])
		return (ft_strdup(""));
	value = getenv(var_name);
	if (value)
		return (ft_strdup(value));
	return (ft_strdup(""));
}

char	*expand_exit_status(void)
{
	return (ft_itoa(g_last_exit_status));
}

static int	is_var_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}

char	*expand_variables(const char *str)
{
	if (!str)
		return (NULL);
	return (ft_strdup(str));
}

char	*process_quotes(const char *str)
{
	return (expand_variables(str));
}
