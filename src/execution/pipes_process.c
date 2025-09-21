/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 15:15:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 15:15:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	handle_child_pipes(int prev_pipe_read, int *pipefd, t_command *cur)
{
	reset_signal_handlers();
	if (prev_pipe_read != -1)
	{
		if (dup2(prev_pipe_read, STDIN_FILENO) == -1)
		{
			print_errno_error("dup2");
			exit(1);
		}
		close(prev_pipe_read);
	}
	if (cur->next)
	{
		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
		{
			print_errno_error("dup2");
			exit(1);
		}
		close(pipefd[0]);
		close(pipefd[1]);
	}
}

void	execute_command_in_child(t_command *cur, t_env_var **env_vars)
{
	t_env_var	*env;

	if (handle_redirections(cur) == -1)
		exit(1);
	if (cur->is_builtin)
		exit(execute_builtin_with_env(cur, env_vars));
	else
	{
		env = NULL;
		if (env_vars)
			env = *env_vars;
		exit(execute_external(cur, env));
	}
}

int	wait_for_all_children(pid_t *pids, int cmd_count)
{
	int	status;
	int	i;

	i = 0;
	while (i < cmd_count)
	{
		waitpid(pids[i], &status, 0);
		i++;
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}
