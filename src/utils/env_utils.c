/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Environment variable utilities
 * Helper functions for managing environment variables
 */

// Global environment variable list
t_env_var *g_env_vars = NULL;

/*
 * Initialize environment variable list from envp
 * Creates a linked list copy of the environment variables
 */
t_env_var *init_env(char **envp)
{
    t_env_var *env_list = NULL;
    t_env_var *current = NULL;
    int i = 0;

    if (!envp)
        return (NULL);

    while (envp[i])
    {
        char *equals_pos = ft_strchr(envp[i], '=');
        if (equals_pos)
        {
            t_env_var *new_var = malloc(sizeof(t_env_var));
            if (!new_var)
            {
                free_env(env_list);
                return (NULL);
            }

            // Extract key and value
            size_t key_len = equals_pos - envp[i];
            new_var->key = ft_substr(envp[i], 0, key_len);
            new_var->value = ft_strdup(equals_pos + 1);
            new_var->next = NULL;

            if (!new_var->key || !new_var->value)
            {
                if (new_var->key)
                    free(new_var->key);
                if (new_var->value)
                    free(new_var->value);
                free(new_var);
                free_env(env_list);
                return (NULL);
            }

            // Add to list
            if (!env_list)
            {
                env_list = new_var;
                current = new_var;
            }
            else
            {
                current->next = new_var;
                current = new_var;
            }
        }
        i++;
    }
    return (env_list);
}

/*
 * Search for an environment variable by key
 * Returns the value of the variable or NULL if not found
 */
char *get_env_value(t_env_var *env, const char *key)
{
    t_env_var *current = env;

    if (!key)
        return (NULL);

    while (current)
    {
        if (ft_strncmp(current->key, key, ft_strlen(key)) == 0 
            && ft_strlen(current->key) == ft_strlen(key))
            return (current->value);
        current = current->next;
    }
    return (NULL);
}

/*
 * Set or modify an environment variable
 * If the variable exists, update its value
 * If it doesn't exist, create a new one
 */
void set_env_value(t_env_var **env, const char *key, const char *value)
{
    t_env_var *current = *env;

    if (!key)
        return;

    // Search for existing variable
    while (current)
    {
        if (ft_strncmp(current->key, key, ft_strlen(key)) == 0 
            && ft_strlen(current->key) == ft_strlen(key))
        {
            // Update existing variable
            free(current->value);
            current->value = ft_strdup(value ? value : "");
            return;
        }
        current = current->next;
    }

    // Create new variable
    t_env_var *new_var = malloc(sizeof(t_env_var));
    if (!new_var)
        return;

    new_var->key = ft_strdup(key);
    new_var->value = ft_strdup(value ? value : "");
    new_var->next = *env;

    if (!new_var->key || !new_var->value)
    {
        if (new_var->key)
            free(new_var->key);
        if (new_var->value)
            free(new_var->value);
        free(new_var);
        return;
    }

    *env = new_var;
}

/*
 * Remove an environment variable by key
 */
void unset_env_value(t_env_var **env, const char *key)
{
    t_env_var *current = *env;
    t_env_var *prev = NULL;

    if (!key || !env)
        return;

    while (current)
    {
        if (ft_strncmp(current->key, key, ft_strlen(key)) == 0 
            && ft_strlen(current->key) == ft_strlen(key))
        {
            // Remove from list
            if (prev)
                prev->next = current->next;
            else
                *env = current->next;

            // Free memory
            free(current->key);
            free(current->value);
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

/*
 * Free the entire environment variable list
 */
void free_env(t_env_var *env)
{
    t_env_var *current = env;
    t_env_var *next;

    while (current)
    {
        next = current->next;
        free(current->key);
        free(current->value);
        free(current);
        current = next;
    }
}

/*
 * Convert environment variable list to array format
 * Used for execve and other system calls
 */
char **env_to_array(t_env_var *env)
{
    t_env_var *current = env;
    int count = 0;
    int i = 0;

    // Count variables
    while (current)
    {
        count++;
        current = current->next;
    }

    // Allocate array
    char **env_array = malloc(sizeof(char *) * (count + 1));
    if (!env_array)
        return (NULL);

    // Fill array
    current = env;
    while (current && i < count)
    {
        size_t key_len = ft_strlen(current->key);
        size_t value_len = ft_strlen(current->value);
        env_array[i] = malloc(key_len + value_len + 2); // +2 for '=' and '\0'
        
        if (!env_array[i])
        {
            // Free previously allocated strings
            while (--i >= 0)
                free(env_array[i]);
            free(env_array);
            return (NULL);
        }

        ft_strlcpy(env_array[i], current->key, key_len + 1);
        ft_strlcat(env_array[i], "=", key_len + 2);
        ft_strlcat(env_array[i], current->value, key_len + value_len + 2);

        current = current->next;
        i++;
    }
    env_array[count] = NULL;
    return (env_array);
}
