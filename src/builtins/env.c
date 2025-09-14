/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Built-in command: env
 * Displays environment variables
 * Usage: env
 */

int builtin_env(t_command *cmd)
{
    extern char **environ;
    int i = 0;
    
    // env command doesn't take arguments in basic implementation
    // If arguments are provided, we ignore them (like bash does)
    (void)cmd;
    
    // Print all environment variables
    while (environ && environ[i])
    {
        ft_putendl_fd(environ[i], STDOUT_FILENO);
        i++;
    }
    
    return (0);
}
