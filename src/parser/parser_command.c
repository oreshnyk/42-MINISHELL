/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_command.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:49 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	allocate_command_arrays(t_command *cmd)
{
	cmd->args = malloc(sizeof(char *) * 64);
	if (!cmd->args)
		return (false);
	cmd->arg_types = malloc(sizeof(t_tkntype) * 64);
	if (!cmd->arg_types)
	{
		free(cmd->args);
		return (false);
	}
	return (true);
}

static void	initialize_command_fields(t_command *cmd)
{
	cmd->name = NULL;
	cmd->argc = 0;
	cmd->next = NULL;
	cmd->infile = NULL;
	cmd->outfile = NULL;
	cmd->append = false;
	cmd->heredoc = false;
	cmd->is_builtin = false;
}

t_command	*create_command(void)
{
	t_command	*cmd;

	cmd = malloc(sizeof(t_command));
	if (!cmd)
		return (NULL);
	if (!allocate_command_arrays(cmd))
	{
		free(cmd);
		return (NULL);
	}
	initialize_command_fields(cmd);
	return (cmd);
}

static bool	is_command_match(const char *name, const char *builtin)
{
	size_t	len;

	len = ft_strlen(builtin);
	return (ft_strncmp(name, builtin, len) == 0 && ft_strlen(name) == len);
}

bool	is_builtin_cmd(const char *name)
{
	if (!name)
		return (false);
	return (is_command_match(name, "cd") || is_command_match(name, "echo")
		|| is_command_match(name, "pwd") || is_command_match(name, "export")
		|| is_command_match(name, "unset") || is_command_match(name, "env")
		|| is_command_match(name, "exit") || is_command_match(name, "signals"));
}
