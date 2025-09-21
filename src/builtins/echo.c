/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frubio-i <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 20:43:56 by frubio-i          #+#    #+#             */
/*   Updated: 2025/09/21 20:43:58 by frubio-i         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	builtin_echo(t_command *cmd)
{
	int		i;
	bool	print_newline;

	i = 1;
	print_newline = true;
	if (cmd->args[1] && ft_strncmp(cmd->args[1], "-n", 3) == 0
		&& ft_strlen(cmd->args[1]) == 2)
	{
		print_newline = false;
		i = 2;
	}
	while (cmd->args[i])
	{
		ft_putstr_fd(cmd->args[i], STDOUT_FILENO);
		if (cmd->args[i + 1])
			ft_putchar_fd(' ', STDOUT_FILENO);
		i++;
	}
	if (print_newline)
		ft_putchar_fd('\n', STDOUT_FILENO);
	return (0);
}
