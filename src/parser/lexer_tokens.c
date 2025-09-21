/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_tokens.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:10 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	skip_whitespace(char *input, int i)
{
	while (input[i] && input[i] == ' ')
		i++;
	return (i);
}

static int	skip_quoted_token(char *input, int i)
{
	char	quote;

	quote = input[i++];
	while (input[i] && input[i] != quote)
		i++;
	if (input[i])
		i++;
	return (i);
}

static int	skip_regular_token(char *input, int i)
{
	while (input[i] && input[i] != ' ' && input[i] != '\''
		&& input[i] != '"' && input[i] != '|')
		i++;
	if (input[i] == '|')
		i++;
	return (i);
}

int	count_tokens(char *input)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (input[i])
	{
		i = skip_whitespace(input, i);
		if (!input[i])
			break ;
		if (input[i] == '\'' || input[i] == '"')
			i = skip_quoted_token(input, i);
		else
			i = skip_regular_token(input, i);
		count++;
	}
	return (count);
}
