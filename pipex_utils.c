/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joburgos <joburgos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 17:13:18 by joburgos          #+#    #+#             */
/*   Updated: 2025/04/09 21:54:06 by joburgos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include "../libft/libft.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

void	ft_error_handler(int i, char *argv, int exit_code)
{
	if (i == 1)
		perror(argv);
	else if (i == 2)
		perror("pipe");
	else if (i == 3)
		perror("fork");
	else if (i == 4)
	{
		ft_putstr_fd("./pipex: ", 2);
		ft_putstr_fd(argv, 2);
		ft_putstr_fd(": command not found\n", 2);
	}
	else if (i == 5)
	{
		ft_putstr_fd("./pipex: ", 2);
		ft_putstr_fd(argv, 2);
		ft_putstr_fd(": permission denied\n", 2);
	}
	else if (i == 6)
	{
		ft_putstr_fd("./pipex: ", 2);
		ft_putstr_fd(argv, 2);
		ft_putstr_fd(": invalid option\n", 2);
	}
	exit(exit_code);
}
