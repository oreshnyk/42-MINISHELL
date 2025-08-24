// FALTA 42 HEADER !

#include "../../includes/minishell.h"

/*
 * Counts the number of tokens in the input string,
 * handling spaces and quotes.
 */
static int count_tokens(char *input)
{
	int count = 0;
	int i = 0;
	while (input[i])
	{
		while (input[i] && input[i] == ' ')
			i++;
		if (!input[i])
			break;
		if (input[i] == '\'' || input[i] == '"')
		{
			char quote = input[i++];
			while (input[i] && input[i] != quote)
				i++;
			if (input[i])
				i++;
		}
		else
		{
			while (input[i] && input[i] != ' ' && input[i] != '\'' && input[i] != '"' && input[i] != '|')
				i++;
			if (input[i] == '|')
				i++;
		}
		count++;
	}
	return count;
}

/*
 * Extracts a single token from the input string,
 * handling quotes, spaces, pipes, and redirections.
 * Now supports >, >>, <, << tokens.
 * Returns NULL if an unclosed quote is found.
 */
static t_token *get_token(char *input, int *i)
{
	int start = *i;
	int len = 0;
	t_token *token = malloc(sizeof(t_token));
	if (!token)
		return NULL;

	// Handle pipe
	if (input[*i] == '|')
	{
		token->str = ft_substr(input, *i, 1);
		token->type = TK_PIPE;
		(*i)++;
	}
	// Handle redirections: >>, <<, >, <
	else if ((input[*i] == '>' && input[*i + 1] == '>'))
	{
		token->str = ft_substr(input, *i, 2);
		token->type = TK_REDIRECT_APPEND;
		(*i) += 2;
	}
	else if ((input[*i] == '<' && input[*i + 1] == '<'))
	{
		token->str = ft_substr(input, *i, 2);
		token->type = TK_HEREDOC;
		(*i) += 2;
	}
	else if (input[*i] == '>')
	{
		token->str = ft_substr(input, *i, 1);
		token->type = TK_REDIRECT_OUT;
		(*i)++;
	}
	else if (input[*i] == '<')
	{
		token->str = ft_substr(input, *i, 1);
		token->type = TK_REDIRECT_IN;
		(*i)++;
	}
	// Handle quotes
	else if (input[*i] == '\'' || input[*i] == '"')
	{
		char quote = input[(*i)++];
		start = *i;
		while (input[*i] && input[*i] != quote)
			(*i)++;
		len = *i - start;
		if (!input[*i])
		{
			// Free token and return NULL if quote is not closed
			free(token);
			return NULL;
		}
		token->str = ft_substr(input, start, len);
		if (quote == '\'')
			token->type = TK_SINGLE_QUOTE;
		else
			token->type = TK_DOUBLE_QUOTE;
		if (input[*i])
			(*i)++;
	}
	// Handle word
	else
	{
		start = *i;
		while (input[*i] && input[*i] != ' ' && input[*i] != '\'' && input[*i] != '"' &&
			   input[*i] != '|' && input[*i] != '>' && input[*i] != '<')
			(*i)++;
		len = *i - start;
		if (len == 0)
		{
			free(token);
			return NULL;
		}
		token->str = ft_substr(input, start, len);
		token->type = TK_WORD;
	}
	return token;
}

/*
 * Frees an array of t_token pointers and their contents.
 * Can be used anywhere tokens need to be freed.
 */
void free_tokens(t_token **tokens)
{
	int i;

	if (!tokens)
		return;
	i = 0;
	while (tokens[i])
	{
		free(tokens[i]->str);
		free(tokens[i]);
		i++;
	}
	free(tokens);
}

/*
 * Splits the input string into tokens,
 * respecting spaces, quotes, and pipes.
 * Returns a NULL-terminated array of t_token pointers.
 * Returns NULL if an unclosed quote is found.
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
