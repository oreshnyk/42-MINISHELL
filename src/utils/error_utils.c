/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:06:00 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/10 20:31:11 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	print_invalid_args(const char *cmd)
{
	ft_putstr_fd("minishell / error / invalid arguments for: ",
		STDERR_FILENO);
	ft_putendl_fd((char *)cmd, STDERR_FILENO);
}

void	print_memory_error(void)
{
	ft_putendl_fd("minishell / error / memory allocation failed",
		STDERR_FILENO);
}

void	log_event(const char *msg)
{
	ft_putstr_fd("minishell / log / ", STDOUT_FILENO);
	ft_putendl_fd((char *)msg, STDOUT_FILENO);
}
