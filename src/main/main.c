/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frubio-i <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 22:03:37 by frubio-i          #+#    #+#             */
/*   Updated: 2025/09/20 22:03:40 by frubio-i         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Main function: Entry point and shell loop
 * Initializes shell, handles main loop, and cleanup
 */

/*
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
*/
void free_command(t_command *cmd)
{
    int i = 0;
    if (!cmd)
        return;
    if (cmd->args)
    {
        while (cmd->args[i])
        {
            free(cmd->args[i]);
            i++;
        }
        free(cmd->args);
    }
    if (cmd->arg_types)
        free(cmd->arg_types);
    if (cmd->name)
        free(cmd->name);
    if (cmd->infile)
        free(cmd->infile);
    if (cmd->outfile)
        free(cmd->outfile);
    free(cmd);
}

int main(int argc, char **argv, char **envp)
{
    (void)argc;
    (void)argv;

    char *input;
    t_env_var *env_vars = NULL;

    ft_putendl_fd("Welcome to Minishell!", STDOUT_FILENO);

    // Initialize shell environment
    env_vars = init_env(envp);
    if (!env_vars)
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

        // Signal handling is now done automatically by readline
        // Ctrl+C will be handled by the signal handler directly

        if (*input)
            add_history(input);

        // Tokenizer usage
        tokens = tokenize(input);
        if (tokens)
        {
            // debug_print_tokens(tokens, input); // Debug print tokens

            // Syntax error protection
            if (check_syntax_errors(tokens))
            {
                ft_putendl_fd("minishell: syntax error", STDERR_FILENO);
                g_last_exit_status = 2; // Solo esta línea
            }
            else
            {
                // Parse tokens into commands
                t_command *cmds = parse_commands(tokens);
                // debug_print_commands(cmds); // Debug print commands

                // Execute commands with redirections and pipes
                int execute_result = 0;
                if (cmds)
                {
                    execute_result = execute_commands(cmds, &env_vars);
                }

                // Free commands
                t_command *cur = cmds;
                while (cur)
                {
                    t_command *next = cur->next;
                    free_command(cur);
                    cur = next;
                }

                // Check if exit was called
                if (execute_result == -1)
                {
                    free_tokens(tokens);
                    free(input);
                    break; // Exit the main loop
                }
            }
            // Free tokens
            free_tokens(tokens);
        }
        else
        {
            ft_putendl_fd("minishell: syntax error", STDERR_FILENO);
            g_last_exit_status = 2; // Solo esta línea
        }
        free(input);
    }

    // Cleanup and exit
    free_env(env_vars);
    env_vars = NULL;

    return (0);
}
