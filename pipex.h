/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joburgos <joburgos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/04 11:35:20 by joburgos          #+#    #+#             */
/*   Updated: 2025/04/03 18:28:21 by joburgos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <stddef.h>
# include <stdarg.h>
# include <fcntl.h>
# include <sys/wait.h>

void	ft_execution(char *cmd, char **env);
char	**ft_getenv(char **env);
char	*ft_get_cmd_path(char *cmd, char **env);
void	ft_child(int fds[2], char **argv, char **env);
void	ft_error_handler(int i, char *argv, int exit_code);
void	ft_free(char **path);
void	ft_parent(int fds[2], char **argv, char **env);

#endif