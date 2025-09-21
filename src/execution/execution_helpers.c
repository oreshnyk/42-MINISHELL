/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_helpers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 14:16:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 14:16:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	free_paths_array(char **paths)
{
	int	i;

	i = 0;
	while (paths[i])
		free(paths[i++]);
	free(paths);
}

static char	*check_direct_path(char *cmd)
{
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, F_OK | X_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	return (cmd);
}

char	*find_command_path_with_env(char *cmd, t_env_var *env_vars)
{
	char	*path_env;
	char	**paths;
	char	*result;

	if (check_direct_path(cmd) != cmd)
		return (check_direct_path(cmd));
	path_env = get_env_value(env_vars, "PATH");
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	result = search_in_paths(paths, cmd);
	if (!result)
		free_paths_array(paths);
	return (result);
}

int	execute_builtin_with_env(t_command *cmd, t_env_var **env_vars)
{
	t_env_var	*env;

	if (!cmd || !cmd->name)
		return (1);
	env = NULL;
	if (env_vars)
		env = *env_vars;
	return (exec_builtin_cmd(cmd, env_vars, env));
}

int	execute_external(t_command *cmd, t_env_var *env_vars)
{
	char	*cmd_path;
	char	**env_array;

	if (!cmd || !cmd->name)
		return (1);
	cmd_path = find_command_path_with_env(cmd->name, env_vars);
	if (!cmd_path)
	{
		print_cmd_not_found(cmd->name);
		return (127);
	}
	env_array = env_to_array(env_vars);
	if (!env_array)
	{
		free(cmd_path);
		return (1);
	}
	return (exec_path_and_env(cmd_path, cmd, env_array));
}
