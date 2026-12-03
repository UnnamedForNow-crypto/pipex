/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_execution.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbellamn <sbellamn@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 22:58:18 by sbellamn          #+#    #+#             */
/*   Updated: 2026/12/02 22:32:00 by sbellamn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* Resolves executable paths and runs commands with execve. */

#include "pipex.h"

static void	free_string_array(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

static char	*find_env_path(char **env)
{
	int		i;
	char	*path;

	path = NULL;
	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
		{
			path = env[i] + 5;
			break ;
		}
		i++;
	}
	return (path);
}

static char	*search_executable(char **paths, char *cmd)
{
	int	i;

	char *(path_cmd), *(tmp);
	i = 0;
	while (paths[i])
	{
		path_cmd = ft_strjoin(paths[i], "/");
		if (!path_cmd)
			return (NULL);
		tmp = ft_strjoin(path_cmd, cmd);
		free(path_cmd);
		if (!tmp)
			return (NULL);
		if (access(tmp, X_OK) == 0)
			return (free_string_array(paths), tmp);
		free(tmp);
		i++;
	}
	return (NULL);
}

static char	*resolve_command_path(char *cmd, char **envp)
{
	char *(path), *(path_cmd), **(paths);
	if (!cmd || !cmd[0])
		return (NULL);
	if (cmd[0] == '/' || cmd[0] == '.')
	{
		if (access(cmd, X_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	path = find_env_path(envp);
	paths = ft_split(path, ':');
	if (!paths)
		return (NULL);
	path_cmd = search_executable(paths, cmd);
	if (path_cmd)
		return (path_cmd);
	return (free_string_array(paths), NULL);
}

void	execute_command(char *av_cmd, char **envp)
{
	char	**args;

	char *(path_cmd), *(cmd);
	if (!av_cmd || !av_cmd[0])
	{
		write(2, "pipex : empty command\n", sizeof("pipex : empty command\n") - 1);
		exit(127);
	}
	args = ft_split(av_cmd, ' ');
	if (!args)
		exit(1);
	cmd = args[0];
	path_cmd = resolve_command_path(cmd, envp);
	if (!path_cmd)
	{
		write(2, "pipex: command not found\n",
			sizeof("pipex: command not found\n") - 1);
		free_string_array(args);
		exit(127);
	}
	execve(path_cmd, args, envp);
	free(path_cmd);
	free_string_array(args);
	perror("execve");
	exit(126);
}
