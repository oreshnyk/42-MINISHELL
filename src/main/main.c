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
    /* ft_putendl_fd("Phase 1: Infrastructure Setup Complete", STDOUT_FILENO);
    ft_putendl_fd("Project structure created with organized folders:", STDOUT_FILENO);
    ft_putendl_fd("- Parser (lexer, parser, expand)", STDOUT_FILENO);
    ft_putendl_fd("- Execution (exec, pipes, redirections)", STDOUT_FILENO);
    ft_putendl_fd("- Builtins (cd, echo, exit, env, export, unset, pwd)", STDOUT_FILENO);
    ft_putendl_fd("- Utils (signals, env_utils, error)", STDOUT_FILENO);

    // Libft functionality test
    ft_putstr_fd("Libft test - String length of 'Hello': ", STDOUT_FILENO);
    ft_putnbr_fd(ft_strlen("Hello"), STDOUT_FILENO);
    ft_putchar_fd('\n', STDOUT_FILENO); */

    // TODO: Initialize shell environment
    // TODO: Set up signal handlers
    // TODO: Main shell loop with readline
    while (1)
    {
        input = readline(PROMPT);
        if (!input)
        {
            ft_putendl_fd("exit", STDOUT_FILENO);
            break;
        }
        if (*input)
            add_history(input);
        ft_putstr_fd("You entered: ", STDOUT_FILENO);
        ft_putendl_fd(input, STDOUT_FILENO);
        free(input);
    }
    // TODO: Parse and execute commands
    // TODO: Cleanup and exit

    return (0);
}
