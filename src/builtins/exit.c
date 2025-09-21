/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/19 20:01:34 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	is_valid_number(const char *str)
{
	int	i;
	int	min_len;

	i = 0;
	if (!str || !str[0])
		return (0);
	if (str[0] == '+' || str[0] == '-')
		i = 1;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	min_len = 0;
	if (str[0] == '+' || str[0] == '-')
		min_len = 1;
	return (i > min_len);
}

static int	convert_to_exit_range(long long num, int sign)
{
	num *= sign;
	while (num < 0)
		num += 256;
	while (num > 255)
		num -= 256;
	return ((int)num);
}

static int	get_exit_code(const char *str)
{
	long long	num;
	int			sign;
	int			i;

	sign = 1;
	i = 0;
	if (str[0] == '-')
	{
		sign = -1;
		i = 1;
	}
	else if (str[0] == '+')
		i = 1;
	num = 0;
	while (str[i] && num <= 255)
	{
		num = num * 10 + (str[i] - '0');
		i++;
	}
	return (convert_to_exit_range(num, sign));
}

static int	process_exit_args(t_command *cmd)
{
	if (cmd->args[2])
	{
		ft_putendl_fd("minishell: exit: too many arguments", STDERR_FILENO);
		return (1);
	}
	if (!is_valid_number(cmd->args[1]))
	{
		ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
		ft_putstr_fd(cmd->args[1], STDERR_FILENO);
		ft_putendl_fd(": numeric argument required", STDERR_FILENO);
		g_last_exit_status = 2;
		return (-1);
	}
	return (get_exit_code(cmd->args[1]));
}

int	builtin_exit(t_command *cmd)
{
	int	exit_code;

	exit_code = 0;
	ft_putendl_fd("exit", STDERR_FILENO);
	if (cmd->args[1])
		exit_code = process_exit_args(cmd);
	if (exit_code == -1)
		return (-1);
	g_last_exit_status = exit_code;
	return (-1);
}
