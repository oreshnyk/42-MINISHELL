/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frubio-i <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 22:01:57 by frubio-i          #+#    #+#             */
/*   Updated: 2025/09/20 22:02:00 by frubio-i         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Handle pipe token creation
 */
static t_token *handle_pipe_token(char *input, int *i)
{
	t_token *token = malloc(sizeof(t_token));
	if (!token)
		return NULL;
	token->str = ft_substr(input, *i, 1);
	token->type = TK_PIPE;
	(*i)++;
	return token;
}

/*
 * Handle redirection token creation
 */
static t_token *handle_redirect_token(char *input, int *i)
{
	if ((input[*i] == '>' && input[*i + 1] == '>'))
		return create_redirect_token(input, i, 2, TK_REDIRECT_APPEND);
	else if ((input[*i] == '<' && input[*i + 1] == '<'))
		return create_redirect_token(input, i, 2, TK_HEREDOC);
	else if (input[*i] == '>')
		return create_redirect_token(input, i, 1, TK_REDIRECT_OUT);
	else if (input[*i] == '<')
		return create_redirect_token(input, i, 1, TK_REDIRECT_IN);
	return NULL;
}

/*
 * Extracts a single token from the input string
 */
static t_token *get_token(char *input, int *i)
{
	if (input[*i] == '|')
		return handle_pipe_token(input, i);
	else if (input[*i] == '>' || input[*i] == '<')
		return handle_redirect_token(input, i);
	else if (input[*i] == '\'' || input[*i] == '"')
		return handle_quote_token(input, i);
	else
		return handle_word_token(input, i);
}

/*
 * Splits the input string into tokens
 */
t_token **tokenize(char *input)
{
	int i = 0;
	int t = 0;
	int num_tokens = count_tokens(input);
	t_token **tokens = malloc(sizeof(t_token *) * (num_tokens + 1));
	if (!tokens)
		return NULL;
	while (input[i])
	{
		while (input[i] && input[i] == ' ')
			i++;
		if (!input[i])
			break;
		tokens[t] = get_token(input, &i);
		if (!tokens[t])
		{
			// Use the general free_tokens function
			free_tokens(tokens);
			return NULL;
		}
		t++;
	}
	tokens[t] = NULL;
	return tokens;
}
