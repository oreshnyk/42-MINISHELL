/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 18:50:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 18:50:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	init_shell_environment(t_env_var **env_vars, char **envp)
{
	ft_putendl_fd("Welcome to Minishell!", STDOUT_FILENO);
	*env_vars = init_env(envp);
	if (!*env_vars)
	{
		ft_putendl_fd("minishell: failed to initialize environment",
			STDERR_FILENO);
		return (1);
	}
	setup_signal_handlers();
	return (0);
}
