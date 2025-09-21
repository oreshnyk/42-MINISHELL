/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 11:21:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/19 20:01:34 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// No global variables - pass as parameters

/**
 * Simple function to expand a single environment variable
 * Returns the value of the environment variable or empty string if not found
 */
char *expand_env_value(const char *var_name, t_env_var *env_vars)
{
    char *value;

    if (!var_name)
        return (ft_strdup(""));

    value = get_env_value(env_vars, var_name);
    if (value)
        return (ft_strdup(value));

    return (ft_strdup(""));
}

/**
 * Get the value for $? (exit status)
 */
char *get_exit_status_value(int exit_status)
{
    return (ft_itoa(exit_status));
}

/**
 * Expand variables in a token based on its type
 * - TK_SINGLE_QUOTE: NO expansion (return copy)
 * - TK_DOUBLE_QUOTE: DO expansion
 * - TK_WORD: DO expansion
 */
char *expand_token_variable(const char *str, t_tkntype type, t_env_var *env_vars, int exit_status)
{
    // Don't expand variables inside single quotes - CRITICAL FOR BASH COMPATIBILITY
    if (type == TK_SINGLE_QUOTE)
        return (ft_strdup(str));

    // Expand variables in double quotes and regular words
    if (type == TK_DOUBLE_QUOTE || type == TK_WORD)
        return (expand_variables_in_arg(str, env_vars, exit_status));

    // For other token types, return copy
    return (ft_strdup(str));
}

/**
 * Expand variables in a single argument
 * Handles $VAR and $? syntax
 */
char *expand_variables_in_arg(const char *arg, t_env_var *env_vars, int exit_status)
{
    char *result;
    char *pos;
    char *var_start;
    char *var_end;
    char *var_name;
    char *var_value;
    char *before_var;
    char *after_var;
    char *temp;

    if (!arg)
        return (NULL);

    // If no $ found, return copy of original
    pos = ft_strchr(arg, '$');
    if (!pos)
        return (ft_strdup(arg));

    // For now, just handle one variable per argument
    var_start = pos + 1;
    var_end = var_start;

    // Check for special $? case
    if (*var_start == '?')
    {
        var_value = get_exit_status_value(exit_status);
        var_end = var_start + 1;
    }
    else
    {
        // Find end of variable name (alphanumeric + underscore)
        while (*var_end && (ft_isalnum(*var_end) || *var_end == '_'))
            var_end++;

        // Extract variable name
        var_name = malloc(var_end - var_start + 1);
        if (!var_name)
            return (NULL);
        ft_strlcpy(var_name, var_start, var_end - var_start + 1);

        // Get variable value
        var_value = expand_env_value(var_name, env_vars);
        free(var_name);
    }

    // Build result: before + value + after
    before_var = malloc(pos - arg + 1);
    if (!before_var)
    {
        free(var_value);
        return (NULL);
    }
    ft_strlcpy(before_var, arg, pos - arg + 1);

    after_var = ft_strdup(var_end);

    // Combine parts
    temp = ft_strjoin(before_var, var_value);
    result = ft_strjoin(temp, after_var);

    // Cleanup
    free(var_value);
    free(before_var);
    free(after_var);
    free(temp);

    return (result);
}

/**
 * Create a new argument array with expanded variables
 * This is safe because we allocate our own memory
 */
static char **create_expanded_args(t_command *cmd, t_env_var *env_vars, int exit_status)
{
    char **new_args;
    char *expanded;
    int i;

    if (!cmd || !cmd->args)
        return (NULL);

    // Allocate new array
    new_args = malloc(sizeof(char *) * 64);
    if (!new_args)
        return (NULL);

    // Copy and expand each argument using token type information
    for (i = 0; cmd->args[i]; i++)
    {
        // Use token type if available, otherwise fallback to old behavior
        if (cmd->arg_types)
        {
            expanded = expand_token_variable(cmd->args[i], cmd->arg_types[i], env_vars, exit_status);
            new_args[i] = expanded ? expanded : ft_strdup(cmd->args[i]);
        }
        else
        {
            // Fallback to old expansion logic
            if (ft_strchr(cmd->args[i], '$'))
            {
                expanded = expand_variables_in_arg(cmd->args[i], env_vars, exit_status);
                new_args[i] = expanded ? expanded : ft_strdup(cmd->args[i]);
            }
            else
            {
                new_args[i] = ft_strdup(cmd->args[i]);
            }
        }
    }
    new_args[i] = NULL;

    return (new_args);
}

// Note: We create new memory for expanded args
// The original args array belongs to tokens and will be freed by parser
// The new expanded args will be freed when the command structure is cleaned up

/**
 * Expand variables in all arguments of a command
 * Safe version that creates new memory for expanded args
 */
void expand_command_variables(t_command *cmd, t_env_var *env_vars, int exit_status)
{
    char **expanded_args;
    char *expanded_name;

    if (!cmd)
        return;

    // Expand arguments if needed
    if (cmd->args)
    {
        expanded_args = create_expanded_args(cmd, env_vars, exit_status);
        if (expanded_args)
        {
            // Free the original args array first (but not args[0] if it's cmd->name)
            int i = 0;
            while (cmd->args[i])
            {
                // Skip freeing args[0] if it's the same as cmd->name
                if (i > 0 || cmd->args[i] != cmd->name)
                {
                    free(cmd->args[i]);
                }
                i++;
            }
            free(cmd->args);
            // Replace the args array
            cmd->args = expanded_args;
        }
    }

    // Expand command name if needed
    if (cmd->name && ft_strchr(cmd->name, '$'))
    {
        expanded_name = expand_variables_in_arg(cmd->name, env_vars, exit_status);
        if (expanded_name)
        {
            cmd->name = expanded_name;
        }
    }
}
