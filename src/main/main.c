/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 20:19:39 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Main function: Entry point and shell loop
 * Initializes shell, handles main loop, and cleanup
 */
int main(int argc, char **argv, char **envp)
{
    (void)argc;
    (void)argv;
    (void)envp;

    char *input;

    ft_putendl_fd("Welcome to Minishell!", STDOUT_FILENO);

    // TODO: Initialize shell environment
    // TODO: Set up signal handlers

    while (1)
    {
        input = readline(PROMPT);
        t_token **tokens = NULL;
        if (!input)
        {
            ft_putendl_fd("exit", STDOUT_FILENO);
            break;
        }
        if (*input)
            add_history(input);
        // Tokenizer usage
        tokens = tokenize(input);
        if (!tokens)
        {
            ft_putendl_fd("minishell: syntax error", STDERR_FILENO);
            free(input);
            continue;
        }
        ft_putstr_fd("You entered: ", STDOUT_FILENO);
        ft_putendl_fd(input, STDOUT_FILENO);

        // Print each token for debug
        if (tokens)
        {
            int j = 0;
            ft_putendl_fd("Tokens:", STDOUT_FILENO);
            while (tokens[j])
            {
                ft_putstr_fd("  [", STDOUT_FILENO);
                ft_putstr_fd(tokens[j]->str, STDOUT_FILENO);
                ft_putstr_fd("] type: ", STDOUT_FILENO);
                ft_putnbr_fd(tokens[j]->type, STDOUT_FILENO);
                ft_putchar_fd('\n', STDOUT_FILENO);
                j++;
            }

            // Syntax error protection
            if (check_syntax_errors(tokens))
                ft_putendl_fd("minishell: syntax error", STDERR_FILENO);
            else
            {
                // Parse tokens into commands
                t_command *cmds = parse_commands(tokens);
                ft_putendl_fd("Parsed commands:", STDOUT_FILENO);
                t_command *cur = cmds;
                while (cur)
                {
                    ft_putstr_fd("  Command: ", STDOUT_FILENO);
                    if (cur->name)
                        ft_putendl_fd(cur->name, STDOUT_FILENO);
                    else
                        ft_putendl_fd("(null)", STDOUT_FILENO);
                    ft_putstr_fd("    Args:", STDOUT_FILENO);
                    int k = 0;
                    while (cur->args && cur->args[k])
                    {
                        ft_putstr_fd(" [", STDOUT_FILENO);
                        ft_putstr_fd(cur->args[k], STDOUT_FILENO);
                        ft_putstr_fd("]", STDOUT_FILENO);
                        k++;
                    }
                    ft_putchar_fd('\n', STDOUT_FILENO);
                    cur = cur->next;
                }

                // Free commands
                cur = cmds;
                while (cur)
                {
                    t_command *next = cur->next;
                    free(cur->args);
                    free(cur);
                    cur = next;
                }
            }
            // Free tokens
            free_tokens(tokens);
        }
        free(input);
    }
    // TODO: Parse and execute commands
    // TODO: Cleanup and exit

    return (0);
}