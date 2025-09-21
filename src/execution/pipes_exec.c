/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_exec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 15:03:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 15:03:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	fork_and_handle_child(t_command *cur, t_env_var **env_vars,
	int *pipefd, int prev_read)
{
	pid_t	pid;

	pid = fork_process();
	if (pid == -1)
		return (-1);
	if (pid == 0)
	{
		handle_child_pipes(prev_read, pipefd, cur);
		execute_command_in_child(cur, env_vars);
	}
	return (pid);
}

int	exec_pipe_loop(t_command *cmds, t_env_var **env_vars, pid_t *pids, int cnt)
{
	int			pipefd[2];
	int			prev_pipe_read;
	t_command	*cur;
	int			i;

	prev_pipe_read = -1;
	cur = cmds;
	i = 0;
	while (cur && i < cnt)
	{
		if (create_pipe_if_needed(cur, pipefd) == -1)
			return (-1);
		pids[i] = fork_and_handle_child(cur, env_vars, pipefd, prev_pipe_read);
		if (pids[i] == -1)
			return (-1);
		handle_parent_pipes(prev_pipe_read, pipefd, cur);
		prev_pipe_read = get_new_prev_pipe_read(pipefd, cur);
		cur = cur->next;
		i++;
	}
	return (wait_for_all_children(pids, cnt));
}
