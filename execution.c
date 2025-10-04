/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joburgos <joburgos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/02 20:13:53 by joburgos          #+#    #+#             */
/*   Updated: 2025/04/11 17:53:53 by joburgos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include "../libft/libft.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

void	ft_execution(char *cmd, char **env)
{
	char	**args;
	char	*cmd_path;

	args = ft_split(cmd, ' ');
	if (!args)
	{
		perror("malloc");
		exit(1);
	}
	cmd_path = ft_get_cmd_path(args[0], env);
	if (!cmd_path)
	{
		ft_free(args);
		ft_error_handler(4, args[0], 127);
		exit(127);
	}
	if (execve(cmd_path, args, env) == -1)
	{
		perror(cmd_path);
		free(cmd_path);
		ft_free(args);
		exit(127);
	}
	free(cmd_path);
	ft_free(args);
}

void	ft_free(char **path)
{
	int	i;

	i = 0;
	while (path[i])
		free(path[i++]);
	free(path);
}

char	**ft_getenv(char **env)
{
	char	**path;
	int		i;

	path = NULL;
	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
		{
			path = ft_split(env[i] + 5, ':');
			break ;
		}
		i++;
	}
	return (path);
}

static char	*ft_find_cmd_path(char **path, char *cmd)
{
	char	*cmd_path;
	char	*temp_path;
	int		i;

	i = 0;
	while (path[i])
	{
		temp_path = ft_strjoin(path[i], "/");
		cmd_path = ft_strjoin(temp_path, cmd);
		free(temp_path);
		if (access(cmd_path, F_OK) == 0)
			return (cmd_path);
		free(cmd_path);
		i++;
	}
	return (NULL);
}

char	*ft_get_cmd_path(char *cmd, char **env)
{
	char	**path;
	char	*cmd_path;

	path = ft_getenv(env);
	if (!path)
		return (NULL);
	cmd_path = ft_find_cmd_path(path, cmd);
	ft_free(path);
	return (cmd_path);
}
