/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_safe.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 11:05:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:50 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Global variable to track last exit status */
int g_last_exit_status = 0;

/**
 * Expand environment variable
 */
char *expand_env_var(const char *var_name)
{
    char *value;

    if (!var_name || !var_name[0])
        return (ft_strdup(""));

    value = getenv(var_name);
    if (value)
        return (ft_strdup(value));

    return (ft_strdup(""));
}

/**
 * Expand $? (last exit status)
 */
char *expand_exit_status(void)
{
    return (ft_itoa(g_last_exit_status));
}

/**
 * Check if character can be part of variable name
 */
static int is_var_char(char c)
{
    return (ft_isalnum(c) || c == '_');
}

/**
 * Simple variable expansion - no complex quote handling for now
 * This will be a minimal implementation to avoid memory issues
 */
char *expand_variables(const char *str)
{
    char *result;
    int result_len;
    int i;
    int j;

    if (!str)
        return (NULL);

    // For now, return a copy without expansion to avoid memory issues
    // This is a temporary fix - we'll implement proper expansion after fixing memory management
    result_len = ft_strlen(str);
    result = malloc(result_len * 4 + 1); // Extra space for potential expansions
    if (!result)
        return (NULL);

    i = 0;
    j = 0;
    while (str[i])
    {
        if (str[i] == '$' && str[i + 1] == '?')
        {
            // Handle $? expansion
            char *exit_str = expand_exit_status();
            if (exit_str)
            {
                int k = 0;
                while (exit_str[k])
                    result[j++] = exit_str[k++];
                free(exit_str);
            }
            i += 2; // Skip $?
        }
        else if (str[i] == '$' && str[i + 1] && (ft_isalpha(str[i + 1]) || str[i + 1] == '_'))
        {
            // Handle $VAR expansion
            int var_start = i + 1;
            int var_len = 0;
            char *var_name;
            char *var_value;

            // Find variable name length
            while (str[var_start + var_len] && is_var_char(str[var_start + var_len]))
                var_len++;

            if (var_len > 0)
            {
                // Extract variable name
                var_name = malloc(var_len + 1);
                if (var_name)
                {
                    int k = 0;
                    while (k < var_len)
                    {
                        var_name[k] = str[var_start + k];
                        k++;
                    }
                    var_name[k] = '\0';

                    // Get variable value
                    var_value = expand_env_var(var_name);
                    if (var_value)
                    {
                        k = 0;
                        while (var_value[k])
                            result[j++] = var_value[k++];
                        free(var_value);
                    }
                    free(var_name);
                }
                i += var_len + 1; // Skip $VAR
            }
            else
            {
                result[j++] = str[i++];
            }
        }
        else
        {
            result[j++] = str[i++];
        }
    }

    result[j] = '\0';
    return (result);
}

/**
 * Process quotes (legacy function for compatibility)
 */
char *process_quotes(const char *str)
{
    return (expand_variables(str));
}

/**
 * Expand variables in command structure (safe version)
 */
t_command *expand_command_variables(t_command *cmd)
{
    char *expanded;
    int i;

    if (!cmd)
        return (NULL);

    // Expand command name
    if (cmd->name)
    {
        expanded = expand_variables(cmd->name);
        if (expanded)
        {
            // Only replace if expansion was successful and different
            if (ft_strcmp(expanded, cmd->name) != 0)
            {
                free(cmd->name);
                cmd->name = expanded;
            }
            else
            {
                free(expanded);
            }
        }
    }

    // Expand arguments
    i = 0;
    while (cmd->args && cmd->args[i])
    {
        expanded = expand_variables(cmd->args[i]);
        if (expanded)
        {
            // Only replace if expansion was successful and different
            if (ft_strcmp(expanded, cmd->args[i]) != 0)
            {
                free(cmd->args[i]);
                cmd->args[i] = expanded;
            }
            else
            {
                free(expanded);
            }
        }
        i++;
    }

    // Expand input file
    if (cmd->infile)
    {
        expanded = expand_variables(cmd->infile);
        if (expanded)
        {
            if (ft_strcmp(expanded, cmd->infile) != 0)
            {
                free(cmd->infile);
                cmd->infile = expanded;
            }
            else
            {
                free(expanded);
            }
        }
    }

    // Expand output file
    if (cmd->outfile)
    {
        expanded = expand_variables(cmd->outfile);
        if (expanded)
        {
            if (ft_strcmp(expanded, cmd->outfile) != 0)
            {
                free(cmd->outfile);
                cmd->outfile = expanded;
            }
            else
            {
                free(expanded);
            }
        }
    }

    // Recursively expand next command in pipe
    if (cmd->next)
        cmd->next = expand_command_variables(cmd->next);

    return (cmd);
}
