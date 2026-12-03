/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbellamn <sbellamn@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 00:04:28 by sbellamn          #+#    #+#             */
/*   Updated: 2026/12/02 22:32:00 by sbellamn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* Creates the pipeline, redirects descriptors and waits for children. */

#include "pipex.h"

static void	close_pipe(int *fd)
{
	close(fd[0]);
	close(fd[1]);
}

void	run_input_command(int *fd, char **av, char **env)
{
	int	infile;

	infile = open(av[1], O_RDONLY);
	if (infile < 0)
	{
		close_pipe(fd);
		perror("open");
		exit(1);
	}
	close(fd[0]);
	if (dup2(infile, STDIN_FILENO) < 0
		|| dup2(fd[1], STDOUT_FILENO) < 0)
	{
		perror("dup2");
		close(infile);
		close(fd[1]);
		exit(1);
	}
	close(infile);
	close(fd[1]);
	execute_command(av[2], env);
}

void	run_output_command(int *fd, char **av, char **env)
{
	int	outfile;

	outfile = open(av[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (outfile < 0)
	{
		close_pipe(fd);
		perror("open");
		exit(1);
	}
	close(fd[1]);
	if (dup2(fd[0], STDIN_FILENO) < 0
		|| dup2(outfile, STDOUT_FILENO) < 0)
	{
		perror("dup2");
		close(fd[0]);
		close(outfile);
		exit(1);
	}
	close(fd[0]);
	close(outfile);
	execute_command(av[3], env);
}

static int	wait_for_children(pid_t id1, pid_t id2)
{
	int	status;
	pid_t	result;

	while (waitpid(id1, NULL, 0) < 0 && errno == EINTR)
		;
	if (id2 < 0)
		return (1);
	result = waitpid(id2, &status, 0);
	while (result < 0 && errno == EINTR)
		result = waitpid(id2, &status, 0);
	if (result < 0)
		return (perror("waitpid"), 1);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

int	main(int ac, char **av, char **env)
{
	int		pfd[2];
	pid_t	id1;
	pid_t	id2;

	if (ac != 5)
		return (write(2, "./pipex file1 cmd1 cmd2 file2\n",
				sizeof("./pipex file1 cmd1 cmd2 file2\n") - 1), 1);
	if (pipe(pfd) < 0)
		return (perror("pipe"), 1);
	id1 = fork();
	if (id1 < 0)
		return (perror("fork"), close_pipe(pfd), 1);
	if (id1 == 0)
		run_input_command(pfd, av, env);
	id2 = fork();
	if (id2 < 0)
		perror("fork");
	if (id2 == 0)
		run_output_command(pfd, av, env);
	close_pipe(pfd);
	return (wait_for_children(id1, id2));
}
