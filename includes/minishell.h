/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 20:19:39 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
#define MINISHELL_H

/* Standard libraries */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>
#include <termios.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <stdbool.h>

/* Project libraries */
#include "../libft/libft.h"

/* Constants */
#define PROMPT "minishell$ "

/* Data structures */

// Command structure for parser
typedef struct s_command
{
	char *name;				// Command name (e.g., "ls")
	char **args;			// Arguments (args[0] = name)
	int argc;				// Number of arguments
	char *infile;			// For < or <<
	char *outfile;			// For > or >>
	bool append;			// true if >> (append output), false if > (truncate output)
	bool heredoc;			// true if << (heredoc: read input until delimiter), false otherwise
	bool is_builtin;		// true if builtin, false if external (optional)
	struct s_command *next; // Next command (for pipes)
} t_command;

// Token structure for lexer
typedef enum e_tkntype
{
	TK_WORD,			// word / argument
	TK_PIPE,			// |
	TK_REDIRECT_IN,		// <
	TK_REDIRECT_OUT,	// >
	TK_REDIRECT_APPEND, // >>
	TK_HEREDOC,			// <<
	TK_SINGLE_QUOTE,	// '
	TK_DOUBLE_QUOTE		// "
						// Add more types as needed
} t_tkntype;

typedef struct s_token
{
	char *str;
	t_tkntype type;
} t_token;

/* Function prototypes */

/* Main */
int main(int argc, char **argv, char **envp);

/* Parser */
t_token **tokenize(char *input);
t_command *parse_commands(t_token **tokens);
bool check_syntax_errors(t_token **tokens);

/* TODO: Add execution function prototypes */
/* TODO: Add pipe function prototypes */
/* TODO: Add redirection function prototypes */

/* Builtins */
/* TODO: Add builtin function prototypes */

/* Utils */
/* TODO: Add signal handling prototypes */
/* TODO: Add environment utilities prototypes */
/* TODO: Add error handling prototypes */
// Utilities
void free_tokens(t_token **tokens);
// Print
void print_error(const char *msg);
void print_errno_error(const char *msg);
void print_syntax_error(const char *msg);
void print_cmd_not_found(const char *cmd);
void print_permission_denied(const char *cmd);
void print_invalid_args(const char *cmd);
void print_memory_error(void);
// Log
void log_event(const char *msg);

#endif