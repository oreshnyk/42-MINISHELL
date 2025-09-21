/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/22 00:43:26 by frubio-i         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*get_home_directory(t_env_var *env_vars)
{
	char	*home;

	home = get_env_value(env_vars, "HOME");
	if (!home)
	{
		print_error("cd: HOME not set");
		return (NULL);
	}
	return (home);
}

static char	*resolve_path(char *path, t_env_var *env_vars)
{
	char	*home;
	char	*resolved;

	if (path && path[0] == '~')
	{
		home = get_home_directory(env_vars);
		if (!home)
			return (NULL);
		if (path[1] == '\0')
			return (ft_strdup(home));
		else if (path[1] == '/')
		{
			resolved = ft_strjoin(home, &path[1]);
			return (resolved);
		}
	}
	return (ft_strdup(path));
}

static void	print_cd_error(char *path)
{
	if (errno == ENOENT)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd(path, STDERR_FILENO);
		ft_putendl_fd(": No such file or directory", STDERR_FILENO);
	}
	else if (errno == ENOTDIR)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd(path, STDERR_FILENO);
		ft_putendl_fd(": Not a directory", STDERR_FILENO);
	}
	else if (errno == EACCES)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd(path, STDERR_FILENO);
		ft_putendl_fd(": Permission denied", STDERR_FILENO);
	}
	else
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd(path, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
		ft_putendl_fd(strerror(errno), STDERR_FILENO);
	}
}

static char	*get_target_path(t_command *cmd, t_env_var *env_vars)
{
	char	*target_dir;
	char	*resolved_path;

	if (!cmd->args[1])
	{
		target_dir = get_home_directory(env_vars);
		if (!target_dir)
			return (NULL);
		resolved_path = ft_strdup(target_dir);
	}
	else
		resolved_path = resolve_path(cmd->args[1], env_vars);
	return (resolved_path);
}

int	builtin_cd(t_command *cmd, t_env_var **env_vars)
{
	char	*resolved_path;

	if (cmd->args[1] && cmd->args[2])
	{
		ft_putendl_fd("minishell: cd: too many arguments", STDERR_FILENO);
		return (1);
	}
	resolved_path = get_target_path(cmd, *env_vars);
	if (!resolved_path)
		return (1);
	if (chdir(resolved_path) != 0)
	{
		print_cd_error(resolved_path);
		free(resolved_path);
		return (1);
	}
	free(resolved_path);
	return (0);
}
