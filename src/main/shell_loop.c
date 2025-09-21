/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_loop.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 18:50:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 18:50:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	handle_eof_input(void)
{
	ft_putendl_fd("exit", STDOUT_FILENO);
	return (1);
}

static void	add_input_to_history(char *input)
{
	if (*input)
		add_history(input);
}

int	run_shell_loop(t_env_var **env_vars)
{
	char	*input;
	int		process_result;

	while (1)
	{
		input = readline(PROMPT);
		if (!input)
		{
			handle_eof_input();
			break ;
		}
		add_input_to_history(input);
		process_result = process_user_input(input, env_vars);
		free(input);
		if (process_result == -1)
			break ;
	}
	return (0);
}
