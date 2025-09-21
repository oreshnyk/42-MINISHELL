/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/14 11:32:49 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	link_command_to_list(t_command **head, t_command **current,
			t_command *cmd)
{
	if (!*head)
		*head = cmd;
	else
		(*current)->next = cmd;
	*current = cmd;
}

t_command	*parse_commands(t_token **tokens)
{
	t_command	*head;
	t_command	*current;
	t_command	*cmd;
	int			i;

	head = NULL;
	current = NULL;
	i = 0;
	while (tokens && tokens[i])
	{
		cmd = create_command();
		if (!cmd)
			return (NULL);
		i = fill_command_args(cmd, tokens, i);
		link_command_to_list(&head, &current, cmd);
		if (tokens[i] && tokens[i]->type == TK_PIPE)
			i++;
	}
	return (head);
}
