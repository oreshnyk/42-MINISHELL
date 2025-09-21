/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_syntax.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frubio-i <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 22:01:36 by frubio-i          #+#    #+#             */
/*   Updated: 2025/09/20 22:01:44 by frubio-i         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	is_redirect_token(t_tkntype type)
{
	return (type == TK_REDIRECT_IN || type == TK_REDIRECT_OUT
		|| type == TK_HEREDOC || type == TK_REDIRECT_APPEND);
}

static bool	check_first_token(t_token **tokens)
{
	if (!tokens || !tokens[0])
		return (false);
	if (tokens[0]->type == TK_PIPE || is_redirect_token(tokens[0]->type))
		return (true);
	return (false);
}

static bool	check_pipe_errors(t_token **tokens, int i)
{
	if (tokens[i]->type == TK_PIPE)
	{
		if (!tokens[i + 1] || tokens[i + 1]->type == TK_PIPE)
			return (true);
	}
	return (false);
}

static bool	check_redirect_errors(t_token **tokens, int i)
{
	if (is_redirect_token(tokens[i]->type))
	{
		if (!tokens[i + 1] || tokens[i + 1]->type != TK_WORD)
			return (true);
	}
	return (false);
}

bool	check_syntax_errors(t_token **tokens)
{
	int	i;

	if (check_first_token(tokens))
		return (true);
	i = 0;
	while (tokens[i])
	{
		if (check_pipe_errors(tokens, i))
			return (true);
		if (check_redirect_errors(tokens, i))
			return (true);
		i++;
	}
	return (false);
}
