/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 20:19:39 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 09:52:06 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Main function: Entry point and shell loop
 * Initializes shell, handles main loop, and cleanup
 */

// Debug function to print command info (for development only)
static void debug_print_commands(t_command *cmds)
{
    t_command *cur = cmds;
    ft_putendl_fd("Parsed commands:", STDOUT_FILENO);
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

        if (cur->infile)
        {
            ft_putstr_fd("    Infile: ", STDOUT_FILENO);
            ft_putendl_fd(cur->infile, STDOUT_FILENO);
        }
        if (cur->outfile)
        {
            ft_putstr_fd("    Outfile: ", STDOUT_FILENO);
            ft_putendl_fd(cur->outfile, STDOUT_FILENO);
            ft_putstr_fd("    Append: ", STDOUT_FILENO);
            ft_putnbr_fd(cur->append, STDOUT_FILENO);
            ft_putchar_fd('\n', STDOUT_FILENO);
        }
        if (cur->heredoc)
            ft_putendl_fd("    Heredoc: true", STDOUT_FILENO);
        if (cur->is_builtin)
            ft_putendl_fd("    Builtin: true", STDOUT_FILENO);
        else
            ft_putendl_fd("    Builtin: false", STDOUT_FILENO);

        cur = cur->next;
    }
}

// Debug function to print input and tokens (for development only)
static void debug_print_tokens(t_token **tokens, char *input)
{
    int j = 0;
    ft_putstr_fd("You entered: ", STDOUT_FILENO);
    ft_putendl_fd(input, STDOUT_FILENO);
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
}

int main(int argc, char **argv, char **envp)
{
    (void)argc;
    (void)argv;

    char *input;

    ft_putendl_fd("Welcome to Minishell!", STDOUT_FILENO);

    // Initialize shell environment
    g_env_vars = init_env(envp);
    if (!g_env_vars)
    {
        ft_putendl_fd("minishell: failed to initialize environment", STDERR_FILENO);
        return (1);
    }

    // Set up signal handlers
    setup_signal_handlers();

    while (1)
    {
        input = readline(PROMPT);
        t_token **tokens = NULL;
        
        // Handle Ctrl+D (EOF)
        if (!input)
        {
            ft_putendl_fd("exit", STDOUT_FILENO);
            break;
        }
        
        // Check if any signal was received and handle it
        int received_signal = get_received_signal();
        if (received_signal == SIGINT)
        {
            // SIGINT was handled, buffer is cleared, show new prompt
            free(input);
            continue;
        }
        if (*input)
            add_history(input);
        // Tokenizer usage
        tokens = tokenize(input);
        if (tokens)
        {
            debug_print_tokens(tokens, input); // Debug print tokens

            // Syntax error protection
            if (check_syntax_errors(tokens))
                ft_putendl_fd("minishell: syntax error", STDERR_FILENO);
            else
            {
                // Parse tokens into commands
                t_command *cmds = parse_commands(tokens);
                debug_print_commands(cmds); // Debug print commands

                // Execute commands with redirections and pipes
                if (cmds)
                {
                    execute_commands(cmds);
                }

                // Free commands
                t_command *cur = cmds;
                while (cur)
                {
                    t_command *next = cur->next;
                    if (cur->args)
                        free(cur->args);
                    // Note: Don't free name, infile, outfile as they point to token strings
                    // which will be freed when we free tokens
                    free(cur);
                    cur = next;
                }
            }
            // Free tokens
            free_tokens(tokens);
        }
        else
            ft_putendl_fd("minishell: syntax error", STDERR_FILENO);
        free(input);
    }
    // Cleanup and exit
    free_env(g_env_vars);
    g_env_vars = NULL;

    return (0);
}