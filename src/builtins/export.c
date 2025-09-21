/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/19 20:01:34 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

extern char	**environ;

static int	is_valid_identifier(const char *name)
{
	int	i;

	i = 0;
	if (!name || !name[0])
		return (0);
	if (!ft_isalpha(name[0]) && name[0] != '_')
		return (0);
	i = 1;
	while (name[i] && name[i] != '=')
	{
		if (!ft_isalnum(name[i]) && name[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

static void	print_exported_vars(t_env_var *env_vars)
{
	t_env_var	*current;

	current = env_vars;
	while (current)
	{
		ft_putstr_fd("declare -x ", STDOUT_FILENO);
		ft_putstr_fd(current->key, STDOUT_FILENO);
		ft_putstr_fd("=\"", STDOUT_FILENO);
		ft_putstr_fd(current->value, STDOUT_FILENO);
		ft_putendl_fd("\"", STDOUT_FILENO);
		current = current->next;
	}
}

static int	handle_export_error(const char *arg, char *name)
{
	ft_putstr_fd("minishell: export: `", STDERR_FILENO);
	ft_putstr_fd((char *)arg, STDERR_FILENO);
	ft_putendl_fd("': not a valid identifier", STDERR_FILENO);
	if (name)
		free(name);
	return (1);
}

static int	export_single_var(const char *arg, t_env_var **env_vars)
{
	char		*name;
	char		*value;
	const char	*val;
	int			i;

	i = 0;
	while (arg[i] && arg[i] != '=')
		i++;
	name = ft_substr(arg, 0, i);
	if (!name || !is_valid_identifier(name))
		return (handle_export_error(arg, name));
	value = NULL;
	if (arg[i] == '=')
		value = ft_strdup(&arg[i + 1]);
	val = "";
	if (value)
		val = value;
	set_env_value(env_vars, name, val);
	setenv(name, val, 1);
	free(name);
	if (value)
		free(value);
	return (0);
}

int	builtin_export(t_command *cmd, t_env_var **env_vars)
{
	int	i;
	int	exit_status;

	i = 1;
	exit_status = 0;
	if (!cmd->args[1])
	{
		print_exported_vars(*env_vars);
		return (0);
	}
	while (cmd->args[i])
	{
		if (export_single_var(cmd->args[i], env_vars) != 0)
			exit_status = 1;
		i++;
	}
	return (exit_status);
}
