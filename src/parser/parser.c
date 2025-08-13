/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:10 by olreshet         ###   ########.fr       */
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
    cmd->argc = 0;
    cmd->next = NULL;
    return cmd;
}

/*
 * Fills a t_command with arguments from tokens until a pipe or end.
 * Returns the next token index to process.
 */
static int fill_command_args(t_command *cmd, t_token **tokens, int start)
{
    int i = start;
    while (tokens[i] && tokens[i]->type != TK_PIPE)
    {
        if (!cmd->name && (tokens[i]->type == TK_WORD || tokens[i]->type == TK_SINGLE_QUOTE || tokens[i]->type == TK_DOUBLE_QUOTE))
            cmd->name = tokens[i]->str;
        cmd->args[cmd->argc++] = tokens[i]->str;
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
