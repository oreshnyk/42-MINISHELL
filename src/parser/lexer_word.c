/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:10 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	is_word_separator(char c)
{
	return (c == ' ' || c == '\'' || c == '"' || c == '|'
		|| c == '>' || c == '<');
}

static int	calculate_word_length(char *input, int start)
{
	int	len;

	len = 0;
	while (input[start + len] && !is_word_separator(input[start + len]))
		len++;
	return (len);
}

t_token	*handle_word_token(char *input, int *i)
{
	t_token	*token;
	int		start;
	int		len;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	start = *i;
	len = calculate_word_length(input, start);
	if (len == 0)
	{
		free(token);
		return (NULL);
	}
	token->str = ft_substr(input, start, len);
	token->type = TK_WORD;
	*i += len;
	return (token);
}
