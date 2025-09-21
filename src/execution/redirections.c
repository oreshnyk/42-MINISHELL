/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/09/21 15:25:00 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	handle_redirections(t_command *cmd)
{
	if (!cmd)
		return (0);
	if (cmd->infile)
	{
		if (cmd->heredoc)
		{
			if (handle_heredoc(cmd) == -1)
				return (-1);
		}
		else
		{
			if (handle_input_redirection(cmd) == -1)
				return (-1);
		}
	}
	if (cmd->outfile)
	{
		if (handle_output_redirection(cmd) == -1)
			return (-1);
	}
	return (0);
}

int	handle_input_redirection(t_command *cmd)
{
	int	fd;

	fd = open(cmd->infile, O_RDONLY);
	if (fd == -1)
	{
		print_errno_error(cmd->infile);
		return (-1);
	}
	if (dup2(fd, STDIN_FILENO) == -1)
	{
		print_errno_error("dup2");
		close(fd);
		return (-1);
	}
	close(fd);
	return (0);
}

int	handle_output_redirection(t_command *cmd)
{
	int	fd;
	int	flags;

	if (cmd->append)
		flags = O_WRONLY | O_CREAT | O_APPEND;
	else
		flags = O_WRONLY | O_CREAT | O_TRUNC;
	fd = open(cmd->outfile, flags, 0644);
	if (fd == -1)
	{
		print_errno_error(cmd->outfile);
		return (-1);
	}
	if (dup2(fd, STDOUT_FILENO) == -1)
	{
		print_errno_error("dup2");
		close(fd);
		return (-1);
	}
	close(fd);
	return (0);
}

int	handle_heredoc(t_command *cmd)
{
	int		pipefd[2];
	char	*delimiter;

	if (!cmd->infile)
		return (-1);
	delimiter = cmd->infile;
	if (pipe(pipefd) == -1)
	{
		print_errno_error("pipe");
		return (-1);
	}
	handle_heredoc_loop(pipefd, delimiter);
	close(pipefd[1]);
	if (dup2(pipefd[0], STDIN_FILENO) == -1)
	{
		print_errno_error("dup2");
		close(pipefd[0]);
		return (-1);
	}
	close(pipefd[0]);
	return (0);
}
