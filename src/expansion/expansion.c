/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 11:21:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/19 20:01:34 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*expand_env_value(const char *var_name, t_env_var *env_vars)
{
	char	*value;

	if (!var_name)
		return (ft_strdup(""));
	value = get_env_value(env_vars, var_name);
	if (value)
		return (ft_strdup(value));
	return (ft_strdup(""));
}

char	*get_exit_status_value(int exit_status)
{
	return (ft_itoa(exit_status));
}

char	*expand_token_variable(const char *str, t_tkntype type,
			t_env_var *env_vars, int exit_status)
{
	if (type == TK_SINGLE_QUOTE)
		return (ft_strdup(str));
	if (type == TK_DOUBLE_QUOTE || type == TK_WORD)
		return (expand_variables_in_arg(str, env_vars, exit_status));
	return (ft_strdup(str));
}

char	*expand_variables_in_arg(const char *arg, t_env_var *env_vars,
			int exit_status)
{
	char	*pos;
	char	*var_start;
	char	*var_end;
	char	*var_value;

	if (!arg)
		return (NULL);
	pos = ft_strchr(arg, '$');
	if (!pos)
		return (ft_strdup(arg));
	var_start = pos + 1;
	var_value = get_variable_value(var_start, &var_end, env_vars, exit_status);
	if (!var_value)
		return (NULL);
	return (build_result(arg, pos, var_value, var_end));
}

void	expand_command_variables(t_command *cmd, t_env_var *env_vars,
			int exit_status)
{
	char	**expanded_args;
	char	*expanded_name;

	if (!cmd)
		return ;
	if (cmd->args)
	{
		expanded_args = create_expanded_args(cmd, env_vars, exit_status);
		if (expanded_args)
		{
			free_old_args(cmd);
			cmd->args = expanded_args;
		}
	}
	if (cmd->name && ft_strchr(cmd->name, '$'))
	{
		expanded_name = expand_variables_in_arg(cmd->name, env_vars,
				exit_status);
		if (expanded_name)
			cmd->name = expanded_name;
	}
}
