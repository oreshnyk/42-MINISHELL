/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 09:52:06 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Built-in command: echo
 * Prints arguments to stdout with optional -n flag
 */
int builtin_echo(t_command *cmd)
{
    int i = 1;
    bool newline = true;

    if (!cmd || !cmd->args)
        return (0);

    // Process all consecutive -n flags
    while (cmd->args[i] && ft_strncmp(cmd->args[i], "-n", 3) == 0 && ft_strlen(cmd->args[i]) == 2)
    {
        newline = false;
        i++;
    }

    // Print remaining arguments
    while (cmd->args[i])
    {
        ft_putstr_fd(cmd->args[i], STDOUT_FILENO);
        if (cmd->args[i + 1])
            ft_putchar_fd(' ', STDOUT_FILENO);
        i++;
    }

    // Print newline if not suppressed
    if (newline)
        ft_putchar_fd('\n', STDOUT_FILENO);

    return (0);
}
