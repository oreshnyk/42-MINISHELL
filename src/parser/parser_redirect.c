/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_redirect.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:49 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	parse_redirect_in(t_command *cmd, t_token **tokens, int *i)
{
	if (tokens[*i + 1] && tokens[*i + 1]->type == TK_WORD)
		cmd->infile = ft_strdup(tokens[++(*i)]->str);
}

void	parse_heredoc(t_command *cmd, t_token **tokens, int *i)
{
	if (tokens[*i + 1] && tokens[*i + 1]->type == TK_WORD)
	{
		cmd->infile = ft_strdup(tokens[++(*i)]->str);
		cmd->heredoc = true;
	}
}

void	parse_redirect_out(t_command *cmd, t_token **tokens, int *i)
{
	if (tokens[*i + 1] && tokens[*i + 1]->type == TK_WORD)
	{
		cmd->outfile = ft_strdup(tokens[++(*i)]->str);
		cmd->append = false;
	}
}

void	parse_redirect_append(t_command *cmd, t_token **tokens, int *i)
{
	if (tokens[*i + 1] && tokens[*i + 1]->type == TK_WORD)
	{
		cmd->outfile = ft_strdup(tokens[++(*i)]->str);
		cmd->append = true;
	}
}
