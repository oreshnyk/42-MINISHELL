/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_builtins.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 14:44:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 14:44:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	exec_builtin_cmd(t_command *cmd, t_env_var **env_vars, t_env_var *env)
{
	if (!ft_strncmp(cmd->name, "echo", 5) && ft_strlen(cmd->name) == 4)
		return (builtin_echo(cmd));
	else if (!ft_strncmp(cmd->name, "cd", 3) && ft_strlen(cmd->name) == 2)
		return (builtin_cd(cmd, env_vars));
	else if (!ft_strncmp(cmd->name, "pwd", 4) && ft_strlen(cmd->name) == 3)
		return (builtin_pwd(cmd));
	else if (!ft_strncmp(cmd->name, "export", 7) && ft_strlen(cmd->name) == 6)
		return (builtin_export(cmd, env_vars));
	else if (!ft_strncmp(cmd->name, "unset", 6) && ft_strlen(cmd->name) == 5)
		return (builtin_unset(cmd, env_vars));
	else if (!ft_strncmp(cmd->name, "env", 4) && ft_strlen(cmd->name) == 3)
		return (builtin_env(cmd, env));
	else if (!ft_strncmp(cmd->name, "exit", 5) && ft_strlen(cmd->name) == 4)
		return (builtin_exit(cmd));
	else if (!ft_strncmp(cmd->name, "signals", 8) && ft_strlen(cmd->name) == 7)
		return (0);
	print_cmd_not_found(cmd->name);
	return (127);
}

int	execute_single_command(t_command *cmd)
{
	return (execute_single_command_with_env(cmd, NULL));
}
