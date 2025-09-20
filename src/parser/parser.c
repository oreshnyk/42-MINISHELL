/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:49 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Parser: Interprets commands, pipes and redirections
 * Builds command structures from tokens
 */

/*
 * Allocates and initializes a new t_command structure.
 */
static t_command *create_command(void)
{
    t_command *cmd = malloc(sizeof(t_command));
    if (!cmd)
        return NULL;
    cmd->name = NULL;
    cmd->args = malloc(sizeof(char *) * 64); // Max 63 args per command
    if (!cmd->args)
    {
        free(cmd);
        return NULL;
    }
    cmd->arg_types = malloc(sizeof(t_tkntype) * 64); // Track token types for each arg
    if (!cmd->arg_types)
    {
        free(cmd->args);
        free(cmd);
        return NULL;
    }
    cmd->argc = 0;
    cmd->next = NULL;
    cmd->infile = NULL;
    cmd->outfile = NULL;
    cmd->append = false;
    cmd->heredoc = false;
    cmd->is_builtin = false;
    return cmd;
}

// Simple helper to check if a command is a builtin
static bool is_builtin_cmd(const char *name)
{
    if (!name)
        return (false);
    return (!strcmp(name, "cd") || !strcmp(name, "echo") || !strcmp(name, "pwd") || !strcmp(name, "export") || !strcmp(name, "unset") || !strcmp(name, "env") || !strcmp(name, "exit") || !strcmp(name, "signals"));
}

/*
 * Fills a t_command with arguments and redirections from tokens until a pipe or end.
 * Returns the next token index to process.
 */
static int fill_command_args(t_command *cmd, t_token **tokens, int start)
{
    int i = start;
    while (tokens[i] && tokens[i]->type != TK_PIPE)
    {
        if (tokens[i]->type == TK_WORD || tokens[i]->type == TK_SINGLE_QUOTE || tokens[i]->type == TK_DOUBLE_QUOTE)
        {
            // Don't expand variables here - will be done during execution
            char *token_str = ft_strdup(tokens[i]->str);

            if (!cmd->name)
            {
                cmd->name = token_str;
                cmd->is_builtin = is_builtin_cmd(cmd->name);
            }
            cmd->args[cmd->argc] = token_str;
            cmd->arg_types[cmd->argc] = tokens[i]->type; // Store token type for proper expansion
            cmd->argc++;
        }
        else if (tokens[i]->type == TK_REDIRECT_IN)
        {
            if (tokens[i + 1] && tokens[i + 1]->type == TK_WORD)
                cmd->infile = ft_strdup(tokens[++i]->str);
        }
        else if (tokens[i]->type == TK_HEREDOC)
        {
            if (tokens[i + 1] && tokens[i + 1]->type == TK_WORD)
            {
                cmd->infile = ft_strdup(tokens[++i]->str);
                cmd->heredoc = true;
            }
        }
        else if (tokens[i]->type == TK_REDIRECT_OUT)
        {
            if (tokens[i + 1] && tokens[i + 1]->type == TK_WORD)
            {
                cmd->outfile = ft_strdup(tokens[++i]->str);
                cmd->append = false;
            }
        }
        else if (tokens[i]->type == TK_REDIRECT_APPEND)
        {
            if (tokens[i + 1] && tokens[i + 1]->type == TK_WORD)
            {
                cmd->outfile = ft_strdup(tokens[++i]->str);
                cmd->append = true;
            }
        }
        i++;
    }
    cmd->args[cmd->argc] = NULL;
    return i;
}

/*
 * Builds a linked list of t_command from tokens.
 * Each command is separated by pipes and groups its arguments.
 */
t_command *parse_commands(t_token **tokens)
{
    t_command *head = NULL;
    t_command *current = NULL;
    int i = 0;
    while (tokens && tokens[i])
    {
        t_command *cmd = create_command();
        if (!cmd)
            return NULL;
        i = fill_command_args(cmd, tokens, i);
        if (!head)
            head = cmd;
        else
            current->next = cmd;
        current = cmd;
        if (tokens[i] && tokens[i]->type == TK_PIPE)
            i++;
    }
    return head;
}
