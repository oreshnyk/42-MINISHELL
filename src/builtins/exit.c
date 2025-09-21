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

/*
 * Built-in command: exit
 * Exits the shell with optional exit code
 * Usage: exit [n]
 */

static int is_valid_number(const char *str)
{
    int i = 0;

    if (!str || !str[0])
        return (0);

    // Allow leading + or - sign
    if (str[0] == '+' || str[0] == '-')
        i = 1;

    // Check if rest are digits
    while (str[i])
    {
        if (!ft_isdigit(str[i]))
            return (0);
        i++;
    }

    // Must have at least one digit after optional sign
    return (i > (str[0] == '+' || str[0] == '-' ? 1 : 0));
}

static int get_exit_code(const char *str)
{
    long long num;
    int sign = 1;
    int i = 0;

    // Handle sign
    if (str[0] == '-')
    {
        sign = -1;
        i = 1;
    }
    else if (str[0] == '+')
        i = 1;

    // Convert to number
    num = 0;
    while (str[i])
    {
        num = num * 10 + (str[i] - '0');

        // Check for overflow
        if (num > 255)
            break;
        i++;
    }

    num *= sign;

    // Wrap to 0-255 range (bash behavior)
    while (num < 0)
        num += 256;
    while (num > 255)
        num -= 256;

    return ((int)num);
}

int builtin_exit(t_command *cmd)
{
    int exit_code = 0;

    // Print "exit" message (like bash does)
    ft_putendl_fd("exit", STDERR_FILENO);

    // Check arguments
    if (cmd->args[1])
    {
        // Too many arguments
        if (cmd->args[2])
        {
            ft_putendl_fd("minishell: exit: too many arguments", STDERR_FILENO);
            return (1);
        }

        // Validate the exit code argument
        if (!is_valid_number(cmd->args[1]))
        {
            ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
            ft_putstr_fd(cmd->args[1], STDERR_FILENO);
            ft_putendl_fd(": numeric argument required", STDERR_FILENO);
            g_last_exit_status = 2;
            return (-1); // Signal to exit with code 2
        }

        exit_code = get_exit_code(cmd->args[1]);
    }

    // Signal to exit the shell with the specified code
    g_last_exit_status = exit_code;
    return (-1); // Special return value to indicate exit
}
