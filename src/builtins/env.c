/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/19 20:01:34 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Built-in command: env
 * Displays environment variables
 * Usage: env
 */

int builtin_env(t_command *cmd, t_env_var *env_vars)
{
    t_env_var *current = env_vars;

    // env command doesn't take arguments in basic implementation
    // If arguments are provided, we ignore them (like bash does)
    (void)cmd;

    // Print all environment variables
    while (current)
    {
        ft_putstr_fd(current->key, STDOUT_FILENO);
        ft_putstr_fd("=", STDOUT_FILENO);
        ft_putendl_fd(current->value, STDOUT_FILENO);
        current = current->next;
    }

    return (0);
}
