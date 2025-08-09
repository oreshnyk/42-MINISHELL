/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olreshet <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 20:19:39 by olreshet          #+#    #+#             */
/*   Updated: 2025/08/09 20:28:42 by olreshet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int main(int argc, char **argv, char **envp)
{
    (void)argc;
    (void)argv;
    (void)envp;

    ft_putendl_fd("Welcome to Minishell!", STDOUT_FILENO);
    ft_putendl_fd("This is a basic minishell project structure.", STDOUT_FILENO);
    ft_putendl_fd("Libft functions are working:", STDOUT_FILENO);

    // es solo para mirar si funcionan los del libft
    ft_putstr_fd("String length of 'Hello': ", STDOUT_FILENO);
    ft_putnbr_fd(ft_strlen("Hello"), STDOUT_FILENO);
    ft_putchar_fd('\n', STDOUT_FILENO);

    return (0);
}
