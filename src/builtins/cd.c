/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/19 20:01:34 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Built-in command: cd
 * Changes the current working directory
 * Supports relative paths, absolute paths, ~ (home), and no arguments (go to home)
 */

static char *get_home_directory(t_env_var *env_vars)
{
    char *home = get_env_value(env_vars, "HOME");
    if (!home)
    {
        print_error("cd: HOME not set");
        return (NULL);
    }
    return (home);
}

static char *resolve_path(char *path, t_env_var *env_vars)
{
    // Handle ~ expansion to HOME directory
    if (path && path[0] == '~')
    {
        char *home = get_home_directory(env_vars);
        if (!home)
            return (NULL);

        if (path[1] == '\0')
            return (ft_strdup(home));
        else if (path[1] == '/')
        {
            char *resolved = ft_strjoin(home, &path[1]);
            return (resolved);
        }
    }

    // For absolute and relative paths, return as-is
    return (ft_strdup(path));
}

int builtin_cd(t_command *cmd, t_env_var **env_vars)
{
    char *target_dir;
    char *resolved_path;

    // Check for too many arguments
    if (cmd->args[1] && cmd->args[2])
    {
        ft_putendl_fd("minishell: cd: too many arguments", STDERR_FILENO);
        return (1);
    }

    // No arguments - go to HOME
    if (!cmd->args[1])
    {
        target_dir = get_home_directory(*env_vars);
        if (!target_dir)
            return (1);
        resolved_path = ft_strdup(target_dir);
    }
    else
    {
        // Resolve the given path (handle ~ expansion)
        resolved_path = resolve_path(cmd->args[1], *env_vars);
    }

    if (!resolved_path)
        return (1);

    // Try to change directory
    if (chdir(resolved_path) != 0)
    {
        // Print appropriate error message based on errno
        if (errno == ENOENT)
        {
            ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
            ft_putstr_fd(resolved_path, STDERR_FILENO);
            ft_putendl_fd(": No such file or directory", STDERR_FILENO);
        }
        else if (errno == ENOTDIR)
        {
            ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
            ft_putstr_fd(resolved_path, STDERR_FILENO);
            ft_putendl_fd(": Not a directory", STDERR_FILENO);
        }
        else if (errno == EACCES)
        {
            ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
            ft_putstr_fd(resolved_path, STDERR_FILENO);
            ft_putendl_fd(": Permission denied", STDERR_FILENO);
        }
        else
        {
            ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
            ft_putstr_fd(resolved_path, STDERR_FILENO);
            ft_putstr_fd(": ", STDERR_FILENO);
            ft_putendl_fd(strerror(errno), STDERR_FILENO);
        }
        free(resolved_path);
        return (1);
    }

    free(resolved_path);
    return (0);
}
