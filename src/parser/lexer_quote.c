/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_quote.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:10 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static t_tkntype	get_quote_type(char quote)
{
	if (quote == '\'')
		return (TK_SINGLE_QUOTE);
	else
		return (TK_DOUBLE_QUOTE);
}

static int	find_quote_end(char *input, int start, char quote)
{
	int	i;

	i = start;
	while (input[i] && input[i] != quote)
		i++;
	return (i);
}

t_token	*handle_quote_token(char *input, int *i)
{
	t_token	*token;
	char	quote;
	int		start;
	int		end;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	quote = input[(*i)++];
	start = *i;
	end = find_quote_end(input, start, quote);
	if (!input[end])
	{
		free(token);
		return (NULL);
	}
	token->str = ft_substr(input, start, end - start);
	token->type = get_quote_type(quote);
	*i = end + 1;
	return (token);
}
