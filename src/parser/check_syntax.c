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

// Checks for syntax errors in the token list.
// Returns true if a syntax error is found, false otherwise.
bool check_syntax_errors(t_token **tokens)
{
    int i;

    i = 0;
    // Empty input: no syntax error
    if (!tokens || !tokens[0])
        return (false);
    // Pipe or redirection at the start: syntax error
    if (tokens[0]->type == TK_PIPE || tokens[0]->type == TK_REDIRECT_IN || tokens[0]->type == TK_REDIRECT_OUT || tokens[0]->type == TK_HEREDOC || tokens[0]->type == TK_REDIRECT_APPEND)
        return (true);
    while (tokens[i])
    {
        // Double pipe or pipe at the end: syntax error
        if (tokens[i]->type == TK_PIPE)
        {
            if (!tokens[i + 1] || tokens[i + 1]->type == TK_PIPE)
                return (true);
        }
        // Redirection without a following word: syntax error
        if (tokens[i]->type == TK_REDIRECT_IN || tokens[i]->type == TK_REDIRECT_OUT || tokens[i]->type == TK_HEREDOC || tokens[i]->type == TK_REDIRECT_APPEND)
        {
            if (!tokens[i + 1] || tokens[i + 1]->type != TK_WORD)
                return (true);
        }
        i++;
    }
    // No syntax errors found
    return (false);
}
