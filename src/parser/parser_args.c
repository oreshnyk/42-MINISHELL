/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_args.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:49 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	is_word_token(t_tkntype type)
{
	return (type == TK_WORD || type == TK_SINGLE_QUOTE
		|| type == TK_DOUBLE_QUOTE);
}

static void	add_argument_to_command(t_command *cmd, t_token *token)
{
	char	*token_str;

	token_str = ft_strdup(token->str);
	if (!cmd->name)
	{
		cmd->name = token_str;
		cmd->is_builtin = is_builtin_cmd(cmd->name);
	}
	cmd->args[cmd->argc] = token_str;
	cmd->arg_types[cmd->argc] = token->type;
	cmd->argc++;
}

static void	handle_redirection_token(t_command *cmd, t_token **tokens, int *i)
{
	if (tokens[*i]->type == TK_REDIRECT_IN)
		parse_redirect_in(cmd, tokens, i);
	else if (tokens[*i]->type == TK_HEREDOC)
		parse_heredoc(cmd, tokens, i);
	else if (tokens[*i]->type == TK_REDIRECT_OUT)
		parse_redirect_out(cmd, tokens, i);
	else if (tokens[*i]->type == TK_REDIRECT_APPEND)
		parse_redirect_append(cmd, tokens, i);
}

int	fill_command_args(t_command *cmd, t_token **tokens, int start)
{
	int	i;

	i = start;
	while (tokens[i] && tokens[i]->type != TK_PIPE)
	{
		if (is_word_token(tokens[i]->type))
			add_argument_to_command(cmd, tokens[i]);
		else
			handle_redirection_token(cmd, tokens, &i);
		i++;
	}
	cmd->args[cmd->argc] = NULL;
	return (i);
}
