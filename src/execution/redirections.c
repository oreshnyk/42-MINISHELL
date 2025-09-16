/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 09:52:06 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Redirection handling: <, >, >>, <<
 * Manages input/output redirection for commands
 */

/**
 * Handle all redirections for a command
 * Returns 0 on success, -1 on failure
 */
int handle_redirections(t_command *cmd)
{
    if (!cmd)
        return (0);

    // Handle input redirection (< or <<)
    if (cmd->infile)
    {
        if (cmd->heredoc)
        {
            if (handle_heredoc(cmd) == -1)
                return (-1);
        }
        else
        {
            if (handle_input_redirection(cmd) == -1)
                return (-1);
        }
    }

    // Handle output redirection (> or >>)
    if (cmd->outfile)
    {
        if (handle_output_redirection(cmd) == -1)
            return (-1);
    }

    return (0);
}

/**
 * Handle input redirection (<)
 * Redirects stdin from a file
 */
int handle_input_redirection(t_command *cmd)
{
    int fd;

    fd = open(cmd->infile, O_RDONLY);
    if (fd == -1)
    {
        print_errno_error(cmd->infile);
        return (-1);
    }

    if (dup2(fd, STDIN_FILENO) == -1)
    {
        print_errno_error("dup2");
        close(fd);
        return (-1);
    }

    close(fd);
    return (0);
}

/**
 * Handle output redirection (> or >>)
 * Redirects stdout to a file (truncate or append)
 */
int handle_output_redirection(t_command *cmd)
{
    int fd;
    int flags;

    // Set flags based on append mode
    if (cmd->append)
        flags = O_WRONLY | O_CREAT | O_APPEND;
    else
        flags = O_WRONLY | O_CREAT | O_TRUNC;

    fd = open(cmd->outfile, flags, 0644);
    if (fd == -1)
    {
        print_errno_error(cmd->outfile);
        return (-1);
    }

    if (dup2(fd, STDOUT_FILENO) == -1)
    {
        print_errno_error("dup2");
        close(fd);
        return (-1);
    }

    close(fd);
    return (0);
}

/**
 * Handle heredoc (<<)
 * Reads input until delimiter is found
 */
int handle_heredoc(t_command *cmd)
{
    int pipefd[2];
    char *line;
    char *delimiter;

    if (!cmd->infile)
        return (-1);

    delimiter = cmd->infile;

    // Create pipe for heredoc
    if (pipe(pipefd) == -1)
    {
        print_errno_error("pipe");
        return (-1);
    }

    // Read input until delimiter
    while (1)
    {
        line = readline("> ");
        if (!line)
        {
            print_error("warning: here-document delimited by end-of-file");
            break;
        }

        // Check if line matches delimiter
        if (ft_strncmp(line, delimiter, ft_strlen(delimiter) + 1) == 0 &&
            ft_strlen(line) == ft_strlen(delimiter))
        {
            free(line);
            break;
        }

        // Write line to pipe
        write(pipefd[1], line, ft_strlen(line));
        write(pipefd[1], "\n", 1);
        free(line);
    }

    close(pipefd[1]);

    // Redirect stdin from pipe
    if (dup2(pipefd[0], STDIN_FILENO) == -1)
    {
        print_errno_error("dup2");
        close(pipefd[0]);
        return (-1);
    }

    close(pipefd[0]);
    return (0);
}
