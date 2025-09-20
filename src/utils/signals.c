/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 10:30:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Signal handling: Ctrl+C, Ctrl+\, Ctrl+D
 * Manages shell behavior with signals
 */

/**
 * Signal handler for SIGINT (Ctrl+C)
 * Should cancel current input and display new line
 */
static void handle_sigint(int signum)
{
    (void)signum;

    // Update exit status to 130 when Ctrl+C is pressed
    g_last_exit_status = 130;

    // Write newline (async-signal-safe)
    write(STDOUT_FILENO, "\n", 1);

    // Clear the current readline buffer and redisplay prompt
    rl_on_new_line();
    rl_replace_line("", 0);
    rl_redisplay();
}

/**
 * Signal handler for SIGINT when child is running
 * Just writes newline, no prompt redisplay
 */
static void handle_sigint_child(int signum)
{
    (void)signum;

    // Update exit status to 130 when child is interrupted
    g_last_exit_status = 130;

    write(STDOUT_FILENO, "\n", 1);
}

/**
 * Setup signal handlers using signal function
 * Configures behavior for SIGINT and SIGQUIT
 */
void setup_signal_handlers(void)
{
    // Setup SIGINT handler (Ctrl+C)
    signal(SIGINT, handle_sigint);

    // Setup SIGQUIT to be completely ignored (Ctrl+\)
    signal(SIGQUIT, SIG_IGN);
}

/**
 * Set SIGINT handler for when child process is running
 */
void set_sigint_child_handler(void)
{
    signal(SIGINT, handle_sigint_child);
}

/**
 * Reset signal handlers to default behavior
 * Used when executing external commands
 */
void reset_signal_handlers(void)
{
    signal(SIGINT, SIG_DFL);
    signal(SIGQUIT, SIG_DFL);
}

/**
 * Restore SIGINT handler after waiting for child process
 */
void restore_sigint_handler(void)
{
    signal(SIGINT, handle_sigint);
}

/**
 * Get the last received signal number
 * Since we no longer track signals, this always returns 0
 */
int get_received_signal(void)
{
    return (0);
}