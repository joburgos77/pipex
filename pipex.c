/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joburgos <joburgos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 18:31:36 by joburgos          #+#    #+#             */
/*   Updated: 2025/04/10 21:56:06 by joburgos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include "../libft/libft.h"
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <signal.h>

static int	create_pipe(int fds[2], char **argv)
{
	if (pipe(fds) == -1)
	{
		ft_error_handler(2, argv[1], 1);
		return (1);
	}
	return (0);
}

static pid_t	create_child1(int fds[2], char **argv, char **env)
{
	pid_t	child1_pid;

	child1_pid = fork();
	if (child1_pid == -1)
	{
		ft_error_handler(3, argv[1], 1);
		close(fds[0]);
		close(fds[1]);
		return (-1);
	}
	if (child1_pid == 0)
	{
		dup2(fds[1], STDOUT_FILENO);
		close(fds[0]);
		close(fds[1]);
		ft_execution(argv[2], env);
		exit(127);
	}
	return (child1_pid);
}

static pid_t	create_child2(int fds[2], char **argv,
	pid_t child1_pid, char **env)
{
	pid_t	child2_pid;
	int		status;

	child2_pid = fork();
	if (child2_pid == -1)
	{
		ft_error_handler(3, argv[1], 1);
		close(fds[0]);
		close(fds[1]);
		kill(child1_pid, SIGTERM);
		waitpid(child1_pid, &status, 0);
		return (-1);
	}
	if (child2_pid == 0)
	{
		dup2(fds[0], STDIN_FILENO);
		close(fds[0]);
		close(fds[1]);
		ft_execution(argv[3], env);
		exit(1);
	}
	return (child2_pid);
}

static int	wait_for_children(pid_t child1_pid, pid_t child2_pid)
{
	int	status;
	int	exit_code;

	exit_code = 0;
	waitpid(child1_pid, &status, 0);
	if (WIFEXITED(status))
	{
		exit_code = WEXITSTATUS(status);
		if (exit_code != 0)
			return (exit_code);
	}
	waitpid(child2_pid, &status, 0);
	if (WIFEXITED(status))
		exit_code = WEXITSTATUS(status);
	return (exit_code);
}

int	main(int argc, char **argv, char **env)
{
	int		fds[2];
	pid_t	child1_pid;
	pid_t	child2_pid;
	int		exit_code;

	if (argc != 5)
	{
		ft_error_handler(0, NULL, 1);
		return (1);
	}
	if (create_pipe(fds, argv) != 0)
		return (1);
	child1_pid = create_child1(fds, argv, env);
	if (child1_pid == -1)
		return (1);
	child2_pid = create_child2(fds, argv, child1_pid, env);
	if (child2_pid == -1)
		return (1);
	close(fds[0]);
	close(fds[1]);
	exit_code = wait_for_children(child1_pid, child2_pid);
	return (exit_code);
}
