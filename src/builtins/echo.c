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
    int i = 1; // Start after "echo"
    bool print_newline = true;

    // Check for -n flag
    if (cmd->args[1] && ft_strncmp(cmd->args[1], "-n", 3) == 0 && ft_strlen(cmd->args[1]) == 2)
    {
        print_newline = false;
        i = 2; // Skip -n
    }

    // Print arguments separated by spaces
    while (cmd->args[i])
    {
        ft_putstr_fd(cmd->args[i], STDOUT_FILENO);
        if (cmd->args[i + 1])
            ft_putchar_fd(' ', STDOUT_FILENO);
        i++;
    }

    // Print newline unless -n was specified
    if (print_newline)
        ft_putchar_fd('\n', STDOUT_FILENO);

    return (0);
}
