/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_command.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frubio-i <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 20:40:59 by frubio-i          #+#    #+#             */
/*   Updated: 2025/09/21 20:41:03 by frubio-i         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	expand_and_replace(char **target)
{
	char	*expanded;

	if (!*target)
		return ;
	expanded = expand_variables(*target);
	if (expanded)
	{
		if (ft_strcmp(expanded, *target) != 0)
		{
			free(*target);
			*target = expanded;
		}
		else
			free(expanded);
	}
}

t_command	*expand_command_variables(t_command *cmd)
{
	int	i;

	if (!cmd)
		return (NULL);
	expand_and_replace(&cmd->name);
	expand_and_replace(&cmd->infile);
	expand_and_replace(&cmd->outfile);
	i = 0;
	while (cmd->args && cmd->args[i])
	{
		expand_and_replace(&cmd->args[i]);
		i++;
	}
	if (cmd->next)
		cmd->next = expand_command_variables(cmd->next);
	return (cmd);
}
