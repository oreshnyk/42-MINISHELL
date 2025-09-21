/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_fixed.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frubio-i <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 20:41:14 by frubio-i          #+#    #+#             */
/*   Updated: 2025/09/21 20:41:17 by frubio-i         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*expand_token_variable_fixed(const char *str, t_tkntype type,
			t_env_var *env_vars, int exit_status)
{
	if (type == TK_SINGLE_QUOTE)
		return (ft_strdup(str));
	if (type == TK_DOUBLE_QUOTE || type == TK_WORD)
		return (expand_variables_in_arg(str, env_vars, exit_status));
	return (ft_strdup(str));
}

static char	**create_expanded_args_fixed(t_command *cmd, t_token **tokens,
			t_env_var *env_vars)
{
	char	**new_args;

	if (!cmd || !cmd->args || !tokens)
		return (NULL);
	new_args = malloc(sizeof(char *) * 64);
	if (!new_args)
		return (NULL);
	expand_args_loop_fixed(cmd, tokens, env_vars, new_args);
	return (new_args);
}

void	expand_command_variables_fixed(t_command *cmd, t_token **tokens,
			t_env_var *env_vars, int exit_status)
{
	char	**expanded_args;
	char	*expanded_name;

	if (!cmd)
		return ;
	if (cmd->args && tokens)
	{
		expanded_args = create_expanded_args_fixed(cmd, tokens, env_vars);
		if (expanded_args)
		{
			free_old_args(cmd);
			cmd->args = expanded_args;
		}
	}
	if (cmd->name && ft_strchr(cmd->name, '$'))
	{
		expanded_name = expand_variables_in_arg(cmd->name,
				env_vars, exit_status);
		if (expanded_name)
			cmd->name = expanded_name;
	}
}
