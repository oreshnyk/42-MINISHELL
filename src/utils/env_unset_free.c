/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_unset_free.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	remove_env_var_node(t_env_var **env, t_env_var *prev,
			t_env_var *current)
{
	if (prev)
		prev->next = current->next;
	else
		*env = current->next;
	free(current->key);
	free(current->value);
	free(current);
}

void	unset_env_value(t_env_var **env, const char *key)
{
	t_env_var	*current;
	t_env_var	*prev;

	if (!key || !env)
		return ;
	current = *env;
	prev = NULL;
	while (current)
	{
		if (ft_strncmp(current->key, key, ft_strlen(key)) == 0
			&& ft_strlen(current->key) == ft_strlen(key))
		{
			remove_env_var_node(env, prev, current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}

void	free_env(t_env_var *env)
{
	t_env_var	*current;
	t_env_var	*next;

	current = env;
	while (current)
	{
		next = current->next;
		free(current->key);
		free(current->value);
		free(current);
		current = next;
	}
}
