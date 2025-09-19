/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/19 20:01:34 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Built-in command: export
 * Sets and exports environment variables
 * Usage: export [NAME=VALUE]... or export (to list all exported variables)
 */

extern char **environ;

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
    while (name[i] && name[i] != '=')
    {
        if (!ft_isalnum(name[i]) && name[i] != '_')
            return (0);
        i++;
    }

    return (1);
}

static char *extract_var_name(const char *arg)
{
    int i = 0;

    while (arg[i] && arg[i] != '=')
        i++;

    return (ft_substr(arg, 0, i));
}

static char *extract_var_value(const char *arg)
{
    int i = 0;

    while (arg[i] && arg[i] != '=')
        i++;

    if (arg[i] == '=')
        return (ft_strdup(&arg[i + 1]));

    return (NULL);
}

static int set_env_variable(const char *name, const char *value, t_env_var **env_vars)
{
    // Set in our internal environment
    set_env_value(env_vars, name, value ? value : "");

    // Also set in system environment for child processes
    if (setenv(name, value ? value : "", 1) != 0)
    {
        ft_putstr_fd("minishell: export: ", STDERR_FILENO);
        ft_putstr_fd((char *)name, STDERR_FILENO);
        ft_putstr_fd(": ", STDERR_FILENO);
        ft_putendl_fd(strerror(errno), STDERR_FILENO);
        return (1);
    }
    return (0);
}

static void print_exported_vars(t_env_var *env_vars)
{
    t_env_var *current = env_vars;

    while (current)
    {
        ft_putstr_fd("declare -x ", STDOUT_FILENO);
        ft_putstr_fd(current->key, STDOUT_FILENO);
        ft_putstr_fd("=\"", STDOUT_FILENO);
        ft_putstr_fd(current->value, STDOUT_FILENO);
        ft_putendl_fd("\"", STDOUT_FILENO);
        current = current->next;
    }
}

static int export_variable(const char *arg, t_env_var **env_vars)
{
    char *name;
    char *value;
    int result = 0;

    // Extract variable name
    name = extract_var_name(arg);
    if (!name)
        return (1);

    // Validate variable name
    if (!is_valid_identifier(name))
    {
        ft_putstr_fd("minishell: export: `", STDERR_FILENO);
        ft_putstr_fd((char *)arg, STDERR_FILENO);
        ft_putendl_fd("': not a valid identifier", STDERR_FILENO);
        free(name);
        return (1);
    }

    // Extract variable value (if any)
    value = extract_var_value(arg);

    // Set the environment variable
    result = set_env_variable(name, value, env_vars);

    // Cleanup
    free(name);
    if (value)
        free(value);

    return (result);
}

int builtin_export(t_command *cmd, t_env_var **env_vars)
{
    int i = 1;
    int exit_status = 0;

    // No arguments - print all exported variables
    if (!cmd->args[1])
    {
        print_exported_vars(*env_vars);
        return (0);
    }

    // Process each argument
    while (cmd->args[i])
    {
        if (export_variable(cmd->args[i], env_vars) != 0)
            exit_status = 1;
        i++;
    }

    return (exit_status);
}
