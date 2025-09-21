/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 14:56:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 14:56:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	create_pipe_if_needed(t_command *cur, int *pipefd)
{
	if (cur->next)
	{
		if (pipe(pipefd) == -1)
		{
			print_errno_error("pipe");
			return (-1);
		}
	}
	return (0);
}

int	fork_process(void)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		print_errno_error("fork");
	return (pid);
}

void	handle_parent_pipes(int prev_pipe_read, int *pipefd, t_command *cur)
{
	if (prev_pipe_read != -1)
		close(prev_pipe_read);
	if (cur->next)
		close(pipefd[1]);
}

int	get_new_prev_pipe_read(int *pipefd, t_command *cur)
{
	if (cur->next)
		return (pipefd[0]);
	return (-1);
}

pid_t	*allocate_pids(int cmd_count)
{
	pid_t	*pids;

	pids = malloc(sizeof(pid_t) * cmd_count);
	if (!pids)
		print_memory_error();
	return (pids);
}
