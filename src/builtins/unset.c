/* ****************************************static int unset_variable(const char *name, t_env_var **env_vars)
{
    // Validate variable name
    if (!is_valid_identifier(name))
    {
        ft_putstr_fd("minishell: unset: `", STDERR_FILENO);
        ft_putstr_fd((char *)name, STDERR_FILENO);
        ft_putendl_fd("': not a valid identifier", STDERR_FILENO);
        return (1);
    }

    // Remove from our internal environment
    unset_env_value(env_vars, name);********************* */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:50 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Built-in command: unset
 * Removes environment variables from the shell environment
 * Usage: unset [name]...
 */

static int is_valid_identifier(const char *name)
{
    int i = 0;

    if (!name || !name[0])
        return (0);

    // First character must be letter or underscore
    if (!ft_isalpha(name[0]) && name[0] != '_')
        return (0);

    // Subsequent characters must be alphanumeric or underscore
    i = 1;
    while (name[i])
    {
        if (!ft_isalnum(name[i]) && name[i] != '_')
            return (0);
        i++;
    }

    return (1);
}

static int unset_variable(const char *name)
{
    // Validate variable name
    if (!is_valid_identifier(name))
    {
        ft_putstr_fd("minishell: unset: `", STDERR_FILENO);
        ft_putstr_fd((char *)name, STDERR_FILENO);
        ft_putendl_fd("': not a valid identifier", STDERR_FILENO);
        return (1);
    }

    // Remove from our internal environment
    unset_env_value(env_vars, name);

    // Also remove from system environment
    if (unsetenv(name) != 0)
    {
        ft_putstr_fd("minishell: unset: ", STDERR_FILENO);
        ft_putstr_fd((char *)name, STDERR_FILENO);
        ft_putstr_fd(": ", STDERR_FILENO);
        ft_putendl_fd(strerror(errno), STDERR_FILENO);
        return (1);
    }

    return (0);
}

int builtin_unset(t_command *cmd, t_env_var **env_vars)
{
    int i = 1;
    int exit_status = 0;

    // Check if no arguments provided
    if (!cmd->args[1])
    {
        // unset without arguments is not an error in most shells
        // It simply does nothing
        return (0);
    }

    // Process each argument
    while (cmd->args[i])
    {
        if (unset_variable(cmd->args[i], env_vars) != 0)
            exit_status = 1;
        i++;
    }

    return (exit_status);
}
