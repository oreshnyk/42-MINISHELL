/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_fixed_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: krub-dev <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 11:00:00 by krub-dev          #+#    #+#             */
/*   Updated: 2025/01/27 11:00:00 by krub-dev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	skip_redirection_tokens_fixed(t_token **tokens, int *token_index)
{
	while (tokens[*token_index])
	{
		if (tokens[*token_index]->type == TK_WORD
			|| tokens[*token_index]->type == TK_SINGLE_QUOTE
			|| tokens[*token_index]->type == TK_DOUBLE_QUOTE)
			break ;
		(*token_index)++;
		if (!tokens[*token_index])
			break ;
		if (tokens[*token_index]->type == TK_WORD
			|| tokens[*token_index]->type == TK_SINGLE_QUOTE
			|| tokens[*token_index]->type == TK_DOUBLE_QUOTE)
			(*token_index)++;
	}
}

int	find_first_arg_token_fixed(t_token **tokens)
{
	int	token_index;

	token_index = 0;
	while (tokens[token_index])
	{
		if (tokens[token_index]->type == TK_WORD
			|| tokens[token_index]->type == TK_SINGLE_QUOTE
			|| tokens[token_index]->type == TK_DOUBLE_QUOTE)
			break ;
		token_index++;
	}
	return (token_index);
}

char	*expand_arg_with_token_fixed(char *arg, t_token **tokens,
			int token_index, t_env_var *env_vars)
{
	if (tokens[token_index])
	{
		return (expand_token_variable_fixed(arg, tokens[token_index]->type,
				env_vars, g_last_exit_status));
	}
	if (ft_strchr(arg, '$'))
		return (expand_variables_in_arg(arg, env_vars, g_last_exit_status));
	return (ft_strdup(arg));
}

void	expand_args_loop_fixed(t_command *cmd, t_token **tokens,
			t_env_var *env_vars, char **new_args)
{
	int	i;
	int	token_index;

	i = 0;
	token_index = find_first_arg_token_fixed(tokens);
	while (cmd->args[i] && tokens[token_index])
	{
		skip_redirection_tokens_fixed(tokens, &token_index);
		new_args[i] = expand_arg_with_token_fixed(cmd->args[i], tokens,
				token_index, env_vars);
		if (tokens[token_index])
			token_index++;
		i++;
	}
	new_args[i] = NULL;
}
