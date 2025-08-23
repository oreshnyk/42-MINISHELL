/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Prints Error handling and logging
 * Manages error messages and logging for the shell
 */

// Errors
void print_error(const char *msg)
{
    ft_putstr_fd("minishell / error / ", STDERR_FILENO);
    ft_putendl_fd((char *)msg, STDERR_FILENO);
}

void print_errno_error(const char *msg)
{
    ft_putstr_fd("minishell / error / ", STDERR_FILENO);
    ft_putstr_fd((char *)msg, STDERR_FILENO);
    ft_putstr_fd(": ", STDERR_FILENO);
    ft_putendl_fd(strerror(errno), STDERR_FILENO);
}

void print_syntax_error(const char *msg)
{
    ft_putstr_fd("minishell / error / syntax error: ", STDERR_FILENO);
    ft_putendl_fd((char *)msg, STDERR_FILENO);
}

void print_cmd_not_found(const char *cmd)
{
    ft_putstr_fd("minishell / error / command not found: ", STDERR_FILENO);
    ft_putendl_fd((char *)cmd, STDERR_FILENO);
}

void print_permission_denied(const char *cmd)
{
    ft_putstr_fd("minishell / error / permission denied: ", STDERR_FILENO);
    ft_putendl_fd((char *)cmd, STDERR_FILENO);
}

void print_invalid_args(const char *cmd)
{
    ft_putstr_fd("minishell / error / invalid arguments for: ", STDERR_FILENO);
    ft_putendl_fd((char *)cmd, STDERR_FILENO);
}

void print_memory_error(void)
{
    ft_putendl_fd("minishell / error / memory allocation failed", STDERR_FILENO);
}

// Logs
void log_event(const char *msg)
{
    ft_putstr_fd("minishell / log / ", STDOUT_FILENO);
    ft_putendl_fd((char *)msg, STDOUT_FILENO);
}