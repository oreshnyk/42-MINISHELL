/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Built-in command: pwd
 * Prints the current working directory
 */

int builtin_pwd(t_command *cmd)
{
    char *cwd;
    char buffer[PATH_MAX];
    
    (void)cmd; // pwd doesn't use arguments
    
    cwd = getcwd(buffer, sizeof(buffer));
    if (!cwd)
    {
        ft_putstr_fd("minishell: pwd: ", STDERR_FILENO);
        ft_putendl_fd(strerror(errno), STDERR_FILENO);
        return (1);
    }
    
    ft_putendl_fd(cwd, STDOUT_FILENO);
    return (0);
}
