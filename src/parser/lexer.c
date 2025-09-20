/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:10 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
 * Lexer: Basic character analysis for tokenization
 * Low-level functions for parsing input characters
 */

/*
 * Counts the number of tokens in the input string,
 * handling spaces and quotes.
 */
int count_tokens(char *input)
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
 * Create a redirect token with specified length and type
 */
t_token *create_redirect_token(char *input, int *i, int len, t_tkntype type)
{
    t_token *token = malloc(sizeof(t_token));
    if (!token)
        return NULL;
    token->str = ft_substr(input, *i, len);
    token->type = type;
    (*i) += len;
    return token;
}

/*
 * Handle word token creation
 */
t_token *handle_word_token(char *input, int *i)
{
    int start;
    int len;
    t_token *token = malloc(sizeof(t_token));
    if (!token)
        return NULL;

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
    return token;
}

/*
 * Handle quote token creation
 */
t_token *handle_quote_token(char *input, int *i)
{
    int start;
    int len;
    t_token *token = malloc(sizeof(t_token));
    if (!token)
        return NULL;

    char quote = input[(*i)++];
    start = *i;
    while (input[*i] && input[*i] != quote)
        (*i)++;
    len = *i - start;
    if (!input[*i])
    {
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
