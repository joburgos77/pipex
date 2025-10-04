/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joburgos <joburgos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/02 20:16:13 by joburgos          #+#    #+#             */
/*   Updated: 2025/04/10 20:41:39 by joburgos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include "../libft/libft.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

void	ft_parent(int fds[2], char **argv, char **env)
{
	int	outfile;

	outfile = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (outfile == -1)
	{
		perror(argv[4]);
		ft_error_handler(1, argv[4], 1);
		exit(128);
	}
	dup2(fds[0], STDIN_FILENO);
	dup2(outfile, STDOUT_FILENO);
	close(outfile);
	close(fds[0]);
	close(fds[1]);
	ft_execution(argv[3], env);
	exit(0);
}

void	ft_child(int fds[2], char **argv, char **env)
{
	int	infile;

	if (access(argv[1], F_OK) == -1)
		ft_error_handler(1, argv[1], 1);
	infile = open(argv[1], O_RDONLY);
	if (infile == -1)
	{
		ft_error_handler(1, argv[1], 1);
		exit(1);
	}
	dup2(infile, STDIN_FILENO);
	close(infile);
	dup2(fds[1], STDOUT_FILENO);
	close(fds[0]);
	close(fds[1]);
	ft_execution(argv[2], env);
	exit(0);
}
