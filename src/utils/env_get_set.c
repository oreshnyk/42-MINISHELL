/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_get_set.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_env_value(t_env_var *env, const char *key)
{
	t_env_var	*current;

	current = env;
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

static t_env_var	*create_new_env_var(const char *key, const char *value)
{
	t_env_var	*new_var;

	new_var = malloc(sizeof(t_env_var));
	if (!new_var)
		return (NULL);
	new_var->key = ft_strdup(key);
	if (value)
		new_var->value = ft_strdup(value);
	else
		new_var->value = ft_strdup("");
	new_var->next = NULL;
	if (!new_var->key || !new_var->value)
	{
		if (new_var->key)
			free(new_var->key);
		if (new_var->value)
			free(new_var->value);
		free(new_var);
		return (NULL);
	}
	return (new_var);
}

static int	update_existing_env_var(t_env_var *env, const char *key,
			const char *value)
{
	t_env_var	*current;

	current = env;
	while (current)
	{
		if (ft_strncmp(current->key, key, ft_strlen(key)) == 0
			&& ft_strlen(current->key) == ft_strlen(key))
		{
			free(current->value);
			if (value)
				current->value = ft_strdup(value);
			else
				current->value = ft_strdup("");
			return (1);
		}
		current = current->next;
	}
	return (0);
}

void	set_env_value(t_env_var **env, const char *key, const char *value)
{
	t_env_var	*new_var;

	if (!key)
		return ;
	if (update_existing_env_var(*env, key, value))
		return ;
	new_var = create_new_env_var(key, value);
	if (new_var)
	{
		new_var->next = *env;
		*env = new_var;
	}
}
