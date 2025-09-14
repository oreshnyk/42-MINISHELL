/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_new.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 10:58:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:50 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Global variable to track last exit status */
int g_last_exit_status = 0;

/* Helper function to append string to result */
static void append_to_result(char **result, int *pos, int *capacity, const char *str)
{
    int len;
    int i;

    if (!str)
        return;

    len = ft_strlen(str);

    // Reallocate if needed
    while (*pos + len >= *capacity)
    {
        *capacity *= 2;
        *result = realloc(*result, *capacity);
        if (!*result)
            return;
    }

    // Copy string
    i = 0;
    while (str[i])
    {
        (*result)[*pos] = str[i];
        (*pos)++;
        i++;
    }
}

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
 * Get variable name length starting from position
 */
static int get_var_name_len(const char *str, int pos)
{
    int len = 0;

    if (str[pos] == '?')
        return (1);

    if (!ft_isalpha(str[pos]) && str[pos] != '_')
        return (0);

    while (str[pos + len] && is_var_char(str[pos + len]))
        len++;

    return (len);
}

/**
 * Extract variable name from string
 */
static char *extract_var_name(const char *str, int start, int len)
{
    char *name;
    int i;

    name = malloc(len + 1);
    if (!name)
        return (NULL);

    i = 0;
    while (i < len)
    {
        name[i] = str[start + i];
        i++;
    }
    name[i] = '\0';

    return (name);
}

/**
 * Expand variables in string (handles quotes properly)
 */
char *expand_variables(const char *str)
{
    char *result;
    int capacity = ft_strlen(str) * 2 + 100;
    int pos = 0;
    int i = 0;
    int in_single_quotes = 0;

    if (!str)
        return (NULL);

    result = malloc(capacity);
    if (!result)
        return (NULL);

    while (str[i])
    {
        if (str[i] == '\'' && !in_single_quotes)
        {
            // Start single quotes - no expansion inside
            in_single_quotes = 1;
            result[pos++] = str[i++];
        }
        else if (str[i] == '\'' && in_single_quotes)
        {
            // End single quotes
            in_single_quotes = 0;
            result[pos++] = str[i++];
        }
        else if (str[i] == '"')
        {
            // Double quotes - skip quote but continue expansion
            i++;
            while (str[i] && str[i] != '"')
            {
                if (str[i] == '$' && str[i + 1] && !in_single_quotes)
                {
                    int var_len = get_var_name_len(str, i + 1);
                    if (var_len > 0)
                    {
                        char *var_name = extract_var_name(str, i + 1, var_len);
                        if (var_name)
                        {
                            char *var_value;
                            if (ft_strncmp(var_name, "?", 2) == 0)
                                var_value = expand_exit_status();
                            else
                                var_value = expand_env_var(var_name);

                            if (var_value)
                            {
                                append_to_result(&result, &pos, &capacity, var_value);
                                free(var_value);
                            }
                            free(var_name);
                            i += var_len + 1;
                        }
                        else
                        {
                            result[pos++] = str[i++];
                        }
                    }
                    else
                    {
                        result[pos++] = str[i++];
                    }
                }
                else
                {
                    result[pos++] = str[i++];
                }
            }
            if (str[i] == '"')
                i++; // Skip closing quote
        }
        else if (str[i] == '$' && str[i + 1] && !in_single_quotes)
        {
            // Variable expansion outside quotes
            int var_len = get_var_name_len(str, i + 1);
            if (var_len > 0)
            {
                char *var_name = extract_var_name(str, i + 1, var_len);
                if (var_name)
                {
                    char *var_value;
                    if (ft_strncmp(var_name, "?", 2) == 0)
                        var_value = expand_exit_status();
                    else
                        var_value = expand_env_var(var_name);

                    if (var_value)
                    {
                        append_to_result(&result, &pos, &capacity, var_value);
                        free(var_value);
                    }
                    free(var_name);
                    i += var_len + 1;
                }
                else
                {
                    result[pos++] = str[i++];
                }
            }
            else
            {
                result[pos++] = str[i++];
            }
        }
        else
        {
            // Regular character
            result[pos++] = str[i++];
        }
    }

    result[pos] = '\0';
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
 * Expand variables in command structure
 */
t_command *expand_command_variables(t_command *cmd)
{
    int i;
    char *expanded;

    if (!cmd)
        return (NULL);

    // Expand command name
    if (cmd->name)
    {
        expanded = expand_variables(cmd->name);
        if (expanded)
        {
            free(cmd->name);
            cmd->name = expanded;
        }
    }

    // Expand arguments
    i = 0;
    while (cmd->args && cmd->args[i])
    {
        expanded = expand_variables(cmd->args[i]);
        if (expanded)
        {
            free(cmd->args[i]);
            cmd->args[i] = expanded;
        }
        i++;
    }

    // Expand input file
    if (cmd->infile)
    {
        expanded = expand_variables(cmd->infile);
        if (expanded)
        {
            free(cmd->infile);
            cmd->infile = expanded;
        }
    }

    // Expand output file
    if (cmd->outfile)
    {
        expanded = expand_variables(cmd->outfile);
        if (expanded)
        {
            free(cmd->outfile);
            cmd->outfile = expanded;
        }
    }

    // Recursively expand next command in pipe
    if (cmd->next)
        cmd->next = expand_command_variables(cmd->next);

    return (cmd);
}
