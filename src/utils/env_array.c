/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_array.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	count_env_vars(t_env_var *env)
{
	t_env_var	*current;
	int			count;

	current = env;
	count = 0;
	while (current)
	{
		count++;
		current = current->next;
	}
	return (count);
}

static void	create_env_string(char **env_array, t_env_var *current, int i)
{
	size_t	key_len;
	size_t	value_len;

	key_len = ft_strlen(current->key);
	value_len = ft_strlen(current->value);
	env_array[i] = malloc(key_len + value_len + 2);
	if (env_array[i])
	{
		ft_strlcpy(env_array[i], current->key, key_len + 1);
		ft_strlcat(env_array[i], "=", key_len + 2);
		ft_strlcat(env_array[i], current->value, key_len + value_len + 2);
	}
}

static int	fill_env_array(char **env_array, t_env_var *env, int count)
{
	t_env_var	*current;
	int			i;

	current = env;
	i = 0;
	while (current && i < count)
	{
		create_env_string(env_array, current, i);
		if (!env_array[i])
		{
			while (--i >= 0)
				free(env_array[i]);
			return (0);
		}
		current = current->next;
		i++;
	}
	return (1);
}

char	**env_to_array(t_env_var *env)
{
	char		**env_array;
	int			count;

	count = count_env_vars(env);
	env_array = malloc(sizeof(char *) * (count + 1));
	if (!env_array)
		return (NULL);
	if (!fill_env_array(env_array, env, count))
	{
		free(env_array);
		return (NULL);
	}
	env_array[count] = NULL;
	return (env_array);
}

void	free_env_array(char **env_array)
{
	int	i;

	if (!env_array)
		return ;
	i = 0;
	while (env_array[i])
	{
		free(env_array[i]);
		i++;
	}
	free(env_array);
}
