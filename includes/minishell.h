/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 20:19:39 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:50 by olreshet         ###   ########.fr       */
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
#include <limits.h>
#include <termios.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <stdbool.h>

/* Additional headers for signal handling */
#include <sys/types.h>
#include <sys/signal.h>

/* Project libraries */
#include "../libft/libft.h"

/* Constants */
#define PROMPT "minishell$ "

/* Data structures */

// Token structure for lexer
typedef enum e_tkntype
{
    TK_WORD,            // word / argument
    TK_PIPE,            // |
    TK_REDIRECT_IN,     // <
    TK_REDIRECT_OUT,    // >
    TK_REDIRECT_APPEND, // >>
    TK_HEREDOC,         // <<
    TK_SINGLE_QUOTE,    // '
    TK_DOUBLE_QUOTE     // "
                        // Add more types as needed
} t_tkntype;

// Command structure for parser
typedef struct s_command
{
    char *name;             // Command name (e.g., "ls")
    char **args;            // Arguments (args[0] = name)
    t_tkntype *arg_types;   // Token types for each argument (for proper expansion)
    int argc;               // Number of arguments
    char *infile;           // For < or <<
    char *outfile;          // For > or >>
    bool append;            // true if >> (append output), false if > (truncate output)
    bool heredoc;           // true if << (heredoc: read input until delimiter), false otherwise
    bool is_builtin;        // true if builtin, false if external (optional)
    struct s_command *next; // Next command (for pipes)
} t_command;

// Environment variable structure
typedef struct s_env_var
{
    char *key;
    char *value;
    struct s_env_var *next;
} t_env_var;

typedef struct s_token
{
    char *str;
    t_tkntype type;
} t_token;

/* Function prototypes */

/* Main */
int main(int argc, char **argv, char **envp);

/* Shell functions */
int init_shell_environment(t_env_var **env_vars, char **envp);
int run_shell_loop(t_env_var **env_vars);
int process_user_input(char *input, t_env_var **env_vars);
int process_input_tokens(t_token **tokens, t_env_var **env_vars);
void free_command(t_command *cmd);
void free_command_list(t_command *cmds);
void cleanup_shell_session(char *input, t_token **tokens);

/* Parser */
t_token **tokenize(char *input);
t_command *parse_commands(t_token **tokens);
bool check_syntax_errors(t_token **tokens);

/* Lexer - basic functions */
int count_tokens(char *input);
t_token *create_redirect_token(char *input, int *i, int len, t_tkntype type);
t_token *handle_word_token(char *input, int *i);
t_token *handle_quote_token(char *input, int *i);
void free_tokens(t_token **tokens);

/* Parser helper functions */
t_command *create_command(void);
int fill_command_args(t_command *cmd, t_token **tokens, int start);
void parse_redirect_in(t_command *cmd, t_token **tokens, int *i);
void parse_heredoc(t_command *cmd, t_token **tokens, int *i);
void parse_redirect_out(t_command *cmd, t_token **tokens, int *i);
void parse_redirect_append(t_command *cmd, t_token **tokens, int *i);
bool is_builtin_cmd(const char *name);

/* TODO: Add execution function prototypes */
int execute_commands(t_command *cmds, t_env_var **env_vars);
int execute_single_command(t_command *cmd);
int execute_single_command_with_env(t_command *cmd, t_env_var **env_vars);
int execute_builtin(t_command *cmd);
int execute_builtin_with_env(t_command *cmd, t_env_var **env_vars);
int execute_external(t_command *cmd, t_env_var *env_vars);
char *find_command_path_with_env(char *cmd, t_env_var *env_vars);
void handle_child_process(t_command *cmd, t_env_var **env_vars);
int wait_for_child(pid_t pid);
int exec_builtin_cmd(t_command *cmd, t_env_var **env_vars, t_env_var *env);
int exec_path_and_env(char *cmd_path, t_command *cmd, char **env_array);
char *search_in_paths(char **paths, char *cmd);
void free_paths_array(char **paths);

/* TODO: Add pipe function prototypes */
int execute_piped_commands(t_command *cmds, t_env_var **env_vars);
int setup_pipes(t_command *cmds);
int exec_pipe_loop(t_command *cmds, t_env_var **env_vars, pid_t *pids, int cnt);
void handle_child_pipes(int prev_pipe_read, int *pipefd, t_command *cur);
void execute_command_in_child(t_command *cur, t_env_var **env_vars);
int wait_for_all_children(pid_t *pids, int cmd_count);
pid_t *allocate_pids(int cmd_count);
int create_pipe_if_needed(t_command *cur, int *pipefd);
int fork_process(void);
void handle_parent_pipes(int prev_pipe_read, int *pipefd, t_command *cur);
int get_new_prev_pipe_read(int *pipefd, t_command *cur);

/* TODO: Add redirection function prototypes */
int handle_redirections(t_command *cmd);
int handle_input_redirection(t_command *cmd);
int handle_output_redirection(t_command *cmd);
int handle_heredoc(t_command *cmd);
void handle_heredoc_loop(int *pipefd, char *delimiter);

/* Builtins */
int builtin_echo(t_command *cmd);
int builtin_cd(t_command *cmd, t_env_var **env_vars);
int builtin_pwd(t_command *cmd);
int builtin_export(t_command *cmd, t_env_var **env_vars);
int builtin_unset(t_command *cmd, t_env_var **env_vars);
int builtin_env(t_command *cmd, t_env_var *env_vars);
int builtin_exit(t_command *cmd);
/* TODO: Add other builtin function prototypes */

/* Variable expansion */
extern int g_last_exit_status;
char *expand_env_value(const char *var_name, t_env_var *env_vars);
char *get_exit_status_value(int exit_status);
char *expand_token_variable(const char *str, t_tkntype type, t_env_var *env_vars, int exit_status);
char *expand_token_variable_fixed(const char *str, t_tkntype type, t_env_var *env_vars, int exit_status);
char *expand_variables_in_arg(const char *arg, t_env_var *env_vars, int exit_status);
void expand_command_variables(t_command *cmd, t_env_var *env_vars, int exit_status);
void expand_command_variables_fixed(t_command *cmd, t_token **tokens, t_env_var *env_vars, int exit_status);
char *get_variable_value(char *var_start, char **var_end, t_env_var *env_vars, int exit_status);
char *build_result(const char *arg, char *pos, char *var_value, char *var_end);
char **create_expanded_args(t_command *cmd, t_env_var *env_vars, int exit_status);
void free_old_args(t_command *cmd);
char *expand_arg_with_token_fixed(char *arg, t_token **tokens, int token_index, t_env_var *env_vars);
void skip_redirection_tokens_fixed(t_token **tokens, int *token_index);
int find_first_arg_token_fixed(t_token **tokens);
void expand_args_loop_fixed(t_command *cmd, t_token **tokens, t_env_var *env_vars, char **new_args);

/* Utils */
/* Signal handling */
void setup_signal_handlers(void);
void reset_signal_handlers(void);
void restore_sigint_handler(void);
void set_sigint_child_handler(void);
int get_received_signal(void);
void reset_received_signal(void);
void show_signal_handlers_status(void);

/* Environment variable management */
t_env_var *init_env(char **envp);
char *get_env_value(t_env_var *env, const char *key);
void set_env_value(t_env_var **env, const char *key, const char *value);
void unset_env_value(t_env_var **env, const char *key);
void free_env(t_env_var *env);
char **env_to_array(t_env_var *env);
void free_env_array(char **env_array);

/* TODO: Add error handling prototypes */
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