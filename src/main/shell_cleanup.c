/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_cleanup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 18:50:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 18:50:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	free_command_args(t_command *cmd)
{
	int	i;

	i = 0;
	if (cmd->args)
	{
		while (cmd->args[i])
		{
			free(cmd->args[i]);
			i++;
		}
		free(cmd->args);
	}
}

void	free_command(t_command *cmd)
{
	if (!cmd)
		return ;
	free_command_args(cmd);
	if (cmd->arg_types)
		free(cmd->arg_types);
	if (cmd->name)
		free(cmd->name);
	if (cmd->infile)
		free(cmd->infile);
	if (cmd->outfile)
		free(cmd->outfile);
	free(cmd);
}

void	free_command_list(t_command *cmds)
{
	t_command	*cur;
	t_command	*next;

	cur = cmds;
	while (cur)
	{
		next = cur->next;
		free_command(cur);
		cur = next;
	}
}

void	cleanup_shell_session(char *input, t_token **tokens)
{
	if (tokens)
		free_tokens(tokens);
	if (input)
		free(input);
}
