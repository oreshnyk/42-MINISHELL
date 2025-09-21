/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static t_env_var	*create_env_var(char *envp_entry)
{
	t_env_var	*new_var;
	char		*equals_pos;
	size_t		key_len;

	equals_pos = ft_strchr(envp_entry, '=');
	if (!equals_pos)
		return (NULL);
	new_var = malloc(sizeof(t_env_var));
	if (!new_var)
		return (NULL);
	key_len = equals_pos - envp_entry;
	new_var->key = ft_substr(envp_entry, 0, key_len);
	new_var->value = ft_strdup(equals_pos + 1);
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

static void	add_env_var_to_list(t_env_var **env_list, t_env_var **current,
			t_env_var *new_var)
{
	if (!*env_list)
	{
		*env_list = new_var;
		*current = new_var;
	}
	else
	{
		(*current)->next = new_var;
		*current = new_var;
	}
}

t_env_var	*init_env(char **envp)
{
	t_env_var	*env_list;
	t_env_var	*current;
	t_env_var	*new_var;
	int			i;

	if (!envp)
		return (NULL);
	env_list = NULL;
	current = NULL;
	i = 0;
	while (envp[i])
	{
		new_var = create_env_var(envp[i]);
		if (new_var)
			add_env_var_to_list(&env_list, &current, new_var);
		else if (env_list)
		{
			free_env(env_list);
			return (NULL);
		}
		i++;
	}
	return (env_list);
}
