/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:49 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	g_last_exit_status = 0;

static void	expand_all_commands(t_command *cmds, t_env_var *env_vars)
{
	t_command	*current;

	current = cmds;
	while (current)
	{
		expand_command_variables(current, env_vars, g_last_exit_status);
		current = current->next;
	}
}

int	execute_commands(t_command *cmds, t_env_var **env_vars)
{
	int			result;
	t_command	*current;

	if (!cmds)
		return (0);
	current = cmds;
	while (current)
	{
		expand_command_variables(current, env_vars ? *env_vars : NULL,
			g_last_exit_status);
		current = current->next;
	}
	if (cmds->next)
		result = execute_piped_commands(cmds, env_vars);
	else
		result = execute_single_command_with_env(cmds, env_vars);
	if (result != -1)
		g_last_exit_status = result;
	return (result);
}

static int	exec_builtin_with_redir(t_command *cmd, t_env_var **env_vars)
{
	int	stdin_backup;
	int	stdout_backup;
	int	status;

	stdin_backup = dup(STDIN_FILENO);
	stdout_backup = dup(STDOUT_FILENO);
	if (handle_redirections(cmd) == -1)
	{
		close(stdin_backup);
		close(stdout_backup);
		return (1);
	}
	status = execute_builtin_with_env(cmd, env_vars);
	dup2(stdin_backup, STDIN_FILENO);
	dup2(stdout_backup, STDOUT_FILENO);
	close(stdin_backup);
	close(stdout_backup);
	return (status);
}

static int	execute_external_with_fork(t_command *cmd, t_env_var **env_vars)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		print_errno_error("fork");
		return (1);
	}
	if (pid == 0)
		handle_child_process(cmd, env_vars);
	else
		return (wait_for_child(pid));
	return (0);
}

int	execute_single_command_with_env(t_command *cmd, t_env_var **env_vars)
{
	if (!cmd)
		return (0);
	if (cmd->is_builtin)
		return (exec_builtin_with_redir(cmd, env_vars));
	else
		return (execute_external_with_fork(cmd, env_vars));
}
