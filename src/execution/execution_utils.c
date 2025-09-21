/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 14:24:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 14:24:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	handle_child_process(t_command *cmd, t_env_var **env_vars)
{
	t_env_var	*env;

	reset_signal_handlers();
	if (handle_redirections(cmd) == -1)
		exit(1);
	env = NULL;
	if (env_vars)
		env = *env_vars;
	exit(execute_external(cmd, env));
}

int	wait_for_child(pid_t pid)
{
	int	status;

	set_sigint_child_handler();
	waitpid(pid, &status, 0);
	restore_sigint_handler();
	return (WEXITSTATUS(status));
}

int	execute_builtin(t_command *cmd)
{
	return (execute_builtin_with_env(cmd, NULL));
}

int	exec_path_and_env(char *cmd_path, t_command *cmd, char **env_array)
{
	execve(cmd_path, cmd->args, env_array);
	print_errno_error("execve");
	free(cmd_path);
	free_env_array(env_array);
	return (1);
}

char	*search_in_paths(char **paths, char *cmd)
{
	char	*full_path;
	char	*temp;
	int		i;

	i = 0;
	while (paths[i])
	{
		temp = ft_strjoin(paths[i], "/");
		if (!temp)
			break ;
		full_path = ft_strjoin(temp, cmd);
		free(temp);
		if (!full_path)
			break ;
		if (access(full_path, F_OK | X_OK) == 0)
		{
			free_paths_array(paths);
			return (full_path);
		}
		free(full_path);
		i++;
	}
	return (NULL);
}
