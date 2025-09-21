/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_print.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	print_error(const char *msg)
{
	ft_putstr_fd("minishell / error / ", STDERR_FILENO);
	ft_putendl_fd((char *)msg, STDERR_FILENO);
}

void	print_errno_error(const char *msg)
{
	ft_putstr_fd("minishell / error / ", STDERR_FILENO);
	ft_putstr_fd((char *)msg, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	ft_putendl_fd(strerror(errno), STDERR_FILENO);
}

void	print_syntax_error(const char *msg)
{
	ft_putstr_fd("minishell / error / syntax error: ", STDERR_FILENO);
	ft_putendl_fd((char *)msg, STDERR_FILENO);
}

void	print_cmd_not_found(const char *cmd)
{
	ft_putstr_fd("minishell / error / command not found: ", STDERR_FILENO);
	ft_putendl_fd((char *)cmd, STDERR_FILENO);
}

void	print_permission_denied(const char *cmd)
{
	ft_putstr_fd("minishell / error / permission denied: ", STDERR_FILENO);
	ft_putendl_fd((char *)cmd, STDERR_FILENO);
}
