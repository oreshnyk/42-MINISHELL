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

// Global variable to store the received signal number (as required)
volatile sig_atomic_t g_received_signal = 0;

/**
 * Signal handler for SIGINT (Ctrl+C)
 * Should cancel current input and display new line
 */
static void handle_sigint(int signum)
{
    g_received_signal = signum;
    
    // Write newline (async-signal-safe)
    write(STDOUT_FILENO, "\n", 1);
    
    // Note: The main loop will check g_received_signal and handle prompt redisplay
}

/**
 * Signal handler for SIGQUIT (Ctrl+\)
 * Should have no effect (ignore the signal)
 */
static void handle_sigquit(int signum)
{
    // Do nothing - signal should be completely ignored
    // Don't set g_received_signal for SIGQUIT
    (void)signum;
}

/**
 * Setup signal handlers using sigaction
 * Configures behavior for SIGINT and SIGQUIT
 */
void setup_signal_handlers(void)
{
    struct sigaction sa_int;
    struct sigaction sa_quit;

    // Setup SIGINT handler (Ctrl+C)
    sa_int.sa_handler = handle_sigint;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = SA_RESTART; // Restart interrupted system calls
    sigaction(SIGINT, &sa_int, NULL);

    // Setup SIGQUIT handler (Ctrl+\) - ignore it
    sa_quit.sa_handler = handle_sigquit;
    sigemptyset(&sa_quit.sa_mask);
    sa_quit.sa_flags = SA_RESTART;
    sigaction(SIGQUIT, &sa_quit, NULL);
}

/**
 * Reset signal handlers to default behavior
 * Used when executing external commands
 */
void reset_signal_handlers(void)
{
    struct sigaction sa_default;

    sa_default.sa_handler = SIG_DFL;
    sigemptyset(&sa_default.sa_mask);
    sa_default.sa_flags = 0;

    sigaction(SIGINT, &sa_default, NULL);
    sigaction(SIGQUIT, &sa_default, NULL);
}

/**
 * Get the last received signal number
 * Returns and clears the global signal variable
 */
int get_received_signal(void)
{
    int signal = g_received_signal;
    g_received_signal = 0;
    return (signal);
}

/**
 * Reset the received signal number
 * Clears the global signal variable
 */
void reset_received_signal(void)
{
    g_received_signal = 0;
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
