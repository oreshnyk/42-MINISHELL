/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 18:50:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 18:50:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	main(int argc, char **argv, char **envp)
{
	t_env_var	*env_vars;

	(void)argc;
	(void)argv;
	env_vars = NULL;
	if (init_shell_environment(&env_vars, envp))
		return (1);
	run_shell_loop(&env_vars);
	free_env(env_vars);
	return (0);
}
