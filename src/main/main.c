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
                free(tokens[j]->str);
                free(tokens[j]);
                j++;
            }
            free(tokens);
        }

        free(input);
    }
    // TODO: Parse and execute commands
    // TODO: Cleanup and exit

    return (0);
}
