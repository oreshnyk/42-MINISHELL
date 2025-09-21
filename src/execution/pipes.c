/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 09:52:06 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	count_commands(t_command *cmds)
{
	int			count;
	t_command	*cur;

	count = 0;
	cur = cmds;
	while (cur)
	{
		count++;
		cur = cur->next;
	}
	return (count);
}

int	execute_piped_commands(t_command *cmds, t_env_var **env_vars)
{
	int		cmd_count;
	pid_t	*pids;
	int		result;

	if (!cmds)
		return (-1);
	cmd_count = count_commands(cmds);
	pids = allocate_pids(cmd_count);
	if (!pids)
		return (-1);
	result = exec_pipe_loop(cmds, env_vars, pids, cmd_count);
	free(pids);
	return (result);
}
