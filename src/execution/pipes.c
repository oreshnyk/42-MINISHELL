/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 09:52:06 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Pipe handling: |
 * Manages communication between commands via pipes
 */

/**
 * Count the number of commands in the pipeline
 */
static int count_commands(t_command *cmds)
{
    int count = 0;
    t_command *cur = cmds;

    while (cur)
    {
        count++;
        cur = cur->next;
    }
    return (count);
}

/**
 * Execute piped commands
 * Creates pipes between commands and manages their execution
 */
int execute_piped_commands(t_command *cmds, t_env_var **env_vars)
{
    int cmd_count;
    int pipefd[2];
    int prev_pipe_read = -1;
    pid_t *pids;
    t_command *cur;
    int i = 0;
    int status = 0;

    if (!cmds)
        return (-1);

    cmd_count = count_commands(cmds);

    // Allocate memory for process IDs
    pids = malloc(sizeof(pid_t) * cmd_count);
    if (!pids)
    {
        print_memory_error();
        return (-1);
    }

    cur = cmds;
    while (cur)
    {
        // Create pipe if not the last command
        if (cur->next)
        {
            if (pipe(pipefd) == -1)
            {
                print_errno_error("pipe");
                free(pids);
                return (-1);
            }
        }

        // Fork child process
        pids[i] = fork();
        if (pids[i] == -1)
        {
            print_errno_error("fork");
            free(pids);
            return (-1);
        }

        if (pids[i] == 0) // Child process
        {
            // Reset signal handlers to default for child processes
            reset_signal_handlers();

            // Handle input from previous pipe
            if (prev_pipe_read != -1)
            {
                if (dup2(prev_pipe_read, STDIN_FILENO) == -1)
                {
                    print_errno_error("dup2");
                    exit(1);
                }
                close(prev_pipe_read);
            }

            // Handle output to next pipe
            if (cur->next)
            {
                if (dup2(pipefd[1], STDOUT_FILENO) == -1)
                {
                    print_errno_error("dup2");
                    exit(1);
                }
                close(pipefd[0]);
                close(pipefd[1]);
            }

            // Handle redirections for this command
            if (handle_redirections(cur) == -1)
                exit(1);

            // Execute the command with YOUR environment
            if (cur->is_builtin)
            {
                exit(execute_builtin_with_env(cur, env_vars));
            }
            else
            {
                exit(execute_external(cur, env_vars ? *env_vars : NULL));
            }
        }

        // Parent process: close pipe ends and update variables
        if (prev_pipe_read != -1)
            close(prev_pipe_read);

        if (cur->next)
        {
            close(pipefd[1]);
            prev_pipe_read = pipefd[0];
        }

        cur = cur->next;
        i++;
    }

    // Wait for all child processes
    for (i = 0; i < cmd_count; i++)
    {
        waitpid(pids[i], &status, 0);
    }

    free(pids);
    return (WEXITSTATUS(status));
}
