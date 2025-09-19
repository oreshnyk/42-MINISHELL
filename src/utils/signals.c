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

    // Write newline (async-signal-safe)
    write(STDOUT_FILENO, "\n", 1);

    // Clear the current readline buffer and redisplay prompt
    rl_on_new_line();
    rl_replace_line("", 0);
    rl_redisplay();
}

/**
 * Signal handler for SIGQUIT (Ctrl+\)
 * Should have no effect (ignore the signal)
 */
static void handle_sigquit(int signum)
{
    // Do nothing - signal should be completely ignored
    (void)signum;
}

/**
 * Setup signal handlers using signal function
 * Configures behavior for SIGINT and SIGQUIT
 */
void setup_signal_handlers(void)
{
    // Setup SIGINT handler (Ctrl+C)
    signal(SIGINT, handle_sigint);

    // Setup SIGQUIT handler (Ctrl+\) - ignore it
    signal(SIGQUIT, handle_sigquit);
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
 * Get the last received signal number
 * Since we no longer track signals, this always returns 0
 */
int get_received_signal(void)
{
    return (0);
}

/**
 * Reset the received signal number
 * No-op since we don't track signals anymore
 */
void reset_received_signal(void)
{
    // No-op
}

/**
 * Test function to verify signal handlers are installed
 * Shows the signal handling configuration
 */
void show_signal_handlers_status(void)
{
    ft_putendl_fd("Signal handlers configured:", STDOUT_FILENO);
    ft_putendl_fd("  SIGINT (Ctrl+C): Custom handler - will display new line", STDOUT_FILENO);
    ft_putendl_fd("  SIGQUIT (Ctrl+\\): Custom handler - will be ignored", STDOUT_FILENO);
    ft_putendl_fd("  EOF (Ctrl+D): Handled by readline - will exit minishell", STDOUT_FILENO);
}
