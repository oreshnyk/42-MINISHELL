/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 11:00:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:50 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	update_last_exit_status(int status)
{
	g_last_exit_status = status;
}

char	*get_variable_value(char *var_start, char **var_end,
			t_env_var *env_vars, int exit_status)
{
	char	*var_name;
	char	*var_value;

	if (*var_start == '?')
	{
		*var_end = var_start + 1;
		return (get_exit_status_value(exit_status));
	}
	*var_end = var_start;
	while (**var_end && (ft_isalnum(**var_end) || **var_end == '_'))
		(*var_end)++;
	var_name = malloc(*var_end - var_start + 1);
	if (!var_name)
		return (NULL);
	ft_strlcpy(var_name, var_start, *var_end - var_start + 1);
	var_value = expand_env_value(var_name, env_vars);
	free(var_name);
	return (var_value);
}

char	*build_result(const char *arg, char *pos, char *var_value,
			char *var_end)
{
	char	*before_var;
	char	*after_var;
	char	*temp;
	char	*result;

	before_var = malloc(pos - arg + 1);
	if (!before_var)
	{
		free(var_value);
		return (NULL);
	}
	ft_strlcpy(before_var, arg, pos - arg + 1);
	after_var = ft_strdup(var_end);
	temp = ft_strjoin(before_var, var_value);
	result = ft_strjoin(temp, after_var);
	free(var_value);
	free(before_var);
	free(after_var);
	free(temp);
	return (result);
}
