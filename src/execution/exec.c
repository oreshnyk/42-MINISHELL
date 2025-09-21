/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:49 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Command execution: fork + execve
 * Handles execution of external commands
 */

// Global exit status variable
int g_last_exit_status = 0;

/**
 * Find command path using YOUR PATH environment variable
 */
char *find_command_path_with_env(char *cmd, t_env_var *env_vars)
{
    char *path_env;
    char **paths;
    char *full_path;
    char *temp;
    int i = 0;

    // If command already contains a path, use it directly
    if (ft_strchr(cmd, '/'))
    {
        if (access(cmd, F_OK | X_OK) == 0)
            return (ft_strdup(cmd));
        return (NULL);
    }

    // Get PATH from YOUR environment variables
    path_env = get_env_value(env_vars, "PATH");
    if (!path_env)
        return (NULL);

    // Split PATH into individual directories
    paths = ft_split(path_env, ':');
    if (!paths)
        return (NULL);

    // Try each directory
    while (paths[i])
    {
        temp = ft_strjoin(paths[i], "/");
        if (!temp)
            break;
        full_path = ft_strjoin(temp, cmd);
        free(temp);
        if (!full_path)
            break;

        // Check if command exists and is executable
        if (access(full_path, F_OK | X_OK) == 0)
        {
            // Free paths array
            int j = 0;
            while (paths[j])
                free(paths[j++]);
            free(paths);
            return (full_path);
        }

        free(full_path);
        i++;
    }

    // Free paths array
    i = 0;
    while (paths[i])
        free(paths[i++]);
    free(paths);

    return (NULL);
}

/**
 * Execute commands - main entry point
 */
int execute_commands(t_command *cmds, t_env_var **env_vars)
{
    int result;
    t_command *current;

    if (!cmds)
        return (0);

    // Expand variables in all commands before execution
    current = cmds;
    while (current)
    {
        expand_command_variables(current, env_vars ? *env_vars : NULL, g_last_exit_status);
        current = current->next;
    }

    // Variables are now expanded
    // Check if we have piped commands
    if (cmds->next)
        result = execute_piped_commands(cmds, env_vars);
    else
        result = execute_single_command_with_env(cmds, env_vars);

    // Update global exit status (unless it's -1 which means exit was called)
    if (result != -1)
        g_last_exit_status = result;

    return (result);
}

/**
 * Execute a single command with environment variables
 */
int execute_single_command_with_env(t_command *cmd, t_env_var **env_vars)
{
    pid_t pid;
    int status;

    if (!cmd)
        return (0);

    // Handle redirections first
    if (cmd->is_builtin)
    {
        // For builtins, handle redirections in parent process
        int stdin_backup = dup(STDIN_FILENO);
        int stdout_backup = dup(STDOUT_FILENO);

        if (handle_redirections(cmd) == -1)
        {
            close(stdin_backup);
            close(stdout_backup);
            return (1);
        }

        status = execute_builtin_with_env(cmd, env_vars);

        // Restore original stdin/stdout
        dup2(stdin_backup, STDIN_FILENO);
        dup2(stdout_backup, STDOUT_FILENO);
        close(stdin_backup);
        close(stdout_backup);

        return (status);
    }
    else
    {
        // For external commands, fork and handle redirections in child
        pid = fork();
        if (pid == -1)
        {
            print_errno_error("fork");
            return (1);
        }

        if (pid == 0) // Child process
        {
            // Reset signal handlers to default for child processes
            reset_signal_handlers();

            // Handle redirections
            if (handle_redirections(cmd) == -1)
                exit(1);

            // Execute external command with YOUR environment
            exit(execute_external(cmd, env_vars ? *env_vars : NULL));
        }
        else // Parent process
        {
            // Set special SIGINT handler while waiting for child
            set_sigint_child_handler();

            // Wait for child to complete
            waitpid(pid, &status, 0);

            // Restore normal SIGINT handler
            restore_sigint_handler();

            return (WEXITSTATUS(status));
        }
    }
}

/**
 * Execute builtin command with environment variables
 */
int execute_builtin_with_env(t_command *cmd, t_env_var **env_vars)
{
    if (!cmd || !cmd->name)
        return (1);

    // TODO: Implement builtin function calls
    // This is a placeholder - actual builtin implementations should be added
    if (ft_strncmp(cmd->name, "echo", 5) == 0 && ft_strlen(cmd->name) == 4)
        return builtin_echo(cmd);
    else if (ft_strncmp(cmd->name, "cd", 3) == 0 && ft_strlen(cmd->name) == 2)
        return builtin_cd(cmd, env_vars);
    else if (ft_strncmp(cmd->name, "pwd", 4) == 0 && ft_strlen(cmd->name) == 3)
        return builtin_pwd(cmd);
    else if (ft_strncmp(cmd->name, "export", 7) == 0 && ft_strlen(cmd->name) == 6)
        return builtin_export(cmd, env_vars);
    else if (ft_strncmp(cmd->name, "unset", 6) == 0 && ft_strlen(cmd->name) == 5)
        return builtin_unset(cmd, env_vars);
    else if (ft_strncmp(cmd->name, "env", 4) == 0 && ft_strlen(cmd->name) == 3)
        return builtin_env(cmd, env_vars ? *env_vars : NULL);
    else if (ft_strncmp(cmd->name, "exit", 5) == 0 && ft_strlen(cmd->name) == 4)
        return builtin_exit(cmd);
    else if (ft_strncmp(cmd->name, "signals", 8) == 0 && ft_strlen(cmd->name) == 7)
    {
        return (0);
    }

    print_cmd_not_found(cmd->name);
    return (127);
}

/**
 * Execute external command using YOUR environment
 */
int execute_external(t_command *cmd, t_env_var *env_vars)
{
    char *cmd_path;
    char **env_array;

    if (!cmd || !cmd->name)
        return (1);

    // Find command in YOUR PATH
    cmd_path = find_command_path_with_env(cmd->name, env_vars);
    if (!cmd_path)
    {
        print_cmd_not_found(cmd->name);
        return (127);
    }

    // Convert YOUR environment to array format for execve
    env_array = env_to_array(env_vars);
    if (!env_array)
    {
        free(cmd_path);
        return (1);
    }

    // Execute command with YOUR environment
    if (execve(cmd_path, cmd->args, env_array) == -1)
    {
        print_errno_error(cmd->name);
        free(cmd_path);
        free_env_array(env_array);
        return (126);
    }

    // This should never be reached
    free(cmd_path);
    free_env_array(env_array);
    return (1);
}

/**
 * Execute a single command (no pipes) - backward compatibility
 */
int execute_single_command(t_command *cmd)
{
    return execute_single_command_with_env(cmd, NULL);
}

/**
 * Execute builtin command - backward compatibility
 */
int execute_builtin(t_command *cmd)
{
    return execute_builtin_with_env(cmd, NULL);
}