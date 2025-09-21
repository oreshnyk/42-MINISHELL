/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 18:50:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 18:50:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	handle_syntax_error(void)
{
	ft_putendl_fd("minishell: syntax error", STDERR_FILENO);
	g_last_exit_status = 2;
	return (0);
}

static int	execute_parsed_commands(t_command *cmds, t_env_var **env_vars)
{
	int	execute_result;

	execute_result = 0;
	if (cmds)
		execute_result = execute_commands(cmds, env_vars);
	free_command_list(cmds);
	return (execute_result);
}

int	process_input_tokens(t_token **tokens, t_env_var **env_vars)
{
	t_command	*cmds;
	int			execute_result;

	if (check_syntax_errors(tokens))
		return (handle_syntax_error());
	cmds = parse_commands(tokens);
	execute_result = execute_parsed_commands(cmds, env_vars);
	if (execute_result == -1)
		return (-1);
	return (0);
}

int	process_user_input(char *input, t_env_var **env_vars)
{
	t_token	**tokens;
	int		result;

	tokens = tokenize(input);
	if (!tokens)
		return (handle_syntax_error());
	result = process_input_tokens(tokens, env_vars);
	free_tokens(tokens);
	return (result);
}
