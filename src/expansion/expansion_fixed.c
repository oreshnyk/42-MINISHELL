/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_fixed.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 20:20:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/20 20:20:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * Expand variables in a token based on its type - FIXED VERSION
 * - TK_SINGLE_QUOTE: NO expansion (return copy)
 * - TK_DOUBLE_QUOTE: DO expansion
 * - TK_WORD: DO expansion
 */
char *expand_token_variable_fixed(const char *str, t_tkntype type, t_env_var *env_vars, int exit_status)
{
    // Don't expand variables inside single quotes - THIS IS THE KEY FIX
    if (type == TK_SINGLE_QUOTE)
        return (ft_strdup(str));

    // Expand variables in double quotes and regular words
    if (type == TK_DOUBLE_QUOTE || type == TK_WORD)
        return (expand_variables_in_arg(str, env_vars, exit_status));

    // For other token types, return copy
    return (ft_strdup(str));
}

/**
 * Create expanded args array with token type awareness
 */
static char **create_expanded_args_fixed(t_command *cmd, t_token **tokens, t_env_var *env_vars, int exit_status)
{
    char **new_args;
    char *expanded;
    int i;
    int token_index;

    if (!cmd || !cmd->args || !tokens)
        return (NULL);

    // Allocate new array
    new_args = malloc(sizeof(char *) * 64);
    if (!new_args)
        return (NULL);

    // Find the first token that corresponds to the command arguments
    token_index = 0;
    while (tokens[token_index] &&
           !(tokens[token_index]->type == TK_WORD ||
             tokens[token_index]->type == TK_SINGLE_QUOTE ||
             tokens[token_index]->type == TK_DOUBLE_QUOTE))
        token_index++;

    // Copy and expand each argument using the corresponding token type
    for (i = 0; cmd->args[i] && tokens[token_index]; i++)
    {
        // Skip non-argument tokens (redirections, etc.)
        while (tokens[token_index] &&
               !(tokens[token_index]->type == TK_WORD ||
                 tokens[token_index]->type == TK_SINGLE_QUOTE ||
                 tokens[token_index]->type == TK_DOUBLE_QUOTE))
        {
            token_index++;
            if (tokens[token_index] &&
                (tokens[token_index]->type == TK_WORD ||
                 tokens[token_index]->type == TK_SINGLE_QUOTE ||
                 tokens[token_index]->type == TK_DOUBLE_QUOTE))
                token_index++; // Skip the filename argument after redirection
        }

        if (tokens[token_index])
        {
            expanded = expand_token_variable_fixed(cmd->args[i], tokens[token_index]->type, env_vars, exit_status);
            new_args[i] = expanded ? expanded : ft_strdup(cmd->args[i]);
            token_index++;
        }
        else
        {
            // Fallback if we can't match tokens
            if (ft_strchr(cmd->args[i], '$'))
                expanded = expand_variables_in_arg(cmd->args[i], env_vars, exit_status);
            else
                expanded = ft_strdup(cmd->args[i]);
            new_args[i] = expanded ? expanded : ft_strdup(cmd->args[i]);
        }
    }
    new_args[i] = NULL;

    return (new_args);
}

/**
 * Expand command variables with token type awareness - FIXED VERSION
 */
void expand_command_variables_fixed(t_command *cmd, t_token **tokens, t_env_var *env_vars, int exit_status)
{
    char **expanded_args;
    char *expanded_name;

    if (!cmd)
        return;

    // Expand arguments if needed, preserving quote types
    if (cmd->args && tokens)
    {
        expanded_args = create_expanded_args_fixed(cmd, tokens, env_vars, exit_status);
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

    // Expand command name if needed (command names are never in single quotes)
    if (cmd->name && ft_strchr(cmd->name, '$'))
    {
        expanded_name = expand_variables_in_arg(cmd->name, env_vars, exit_status);
        if (expanded_name)
        {
            cmd->name = expanded_name;
        }
    }
}
