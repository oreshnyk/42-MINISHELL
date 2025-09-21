/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_new.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 10:58:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:50 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*get_expanded_arg(t_command *cmd, int i, t_env_var *env_vars,
			int exit_status)
{
	char	*expanded;

	if (cmd->arg_types)
		expanded = expand_token_variable(cmd->args[i],
				cmd->arg_types[i], env_vars, exit_status);
	else if (ft_strchr(cmd->args[i], '$'))
		expanded = expand_variables_in_arg(cmd->args[i],
				env_vars, exit_status);
	else
		expanded = ft_strdup(cmd->args[i]);
	if (expanded)
		return (expanded);
	else
		return (ft_strdup(cmd->args[i]));
}

char	**create_expanded_args(t_command *cmd, t_env_var *env_vars,
			int exit_status)
{
	char	**new_args;
	int		i;

	if (!cmd || !cmd->args)
		return (NULL);
	new_args = malloc(sizeof(char *) * 64);
	if (!new_args)
		return (NULL);
	i = 0;
	while (cmd->args[i])
	{
		new_args[i] = get_expanded_arg(cmd, i, env_vars, exit_status);
		i++;
	}
	new_args[i] = NULL;
	return (new_args);
}

void	free_old_args(t_command *cmd)
{
	int	i;

	i = 0;
	while (cmd->args[i])
	{
		if (i > 0 || cmd->args[i] != cmd->name)
			free(cmd->args[i]);
		i++;
	}
	free(cmd->args);
}
