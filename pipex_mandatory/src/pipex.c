/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sclaeys <sclaeys@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 23:29:17 by sclaeys           #+#    #+#             */
/*   Updated: 2025/10/08 19:14:40 by sclaeys          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../pipex.h"

static void	execute_cmd(char *cmd, char **env)
{
	char	**cmd_and_flag;
	char	*path;

	cmd_and_flag = ft_split(cmd, ' ');
	if (!cmd_and_flag || !cmd_and_flag[0])
	{
		ft_putendl_fd(cmd, 2);
		ft_putendl_fd("Invalid command", 2);
		error_exit(0);
	}
	path = find_executable_path(cmd_and_flag[0], env);
	if (!path)
	{
		ft_putstr_fd(cmd_and_flag[0], 2);
		ft_putendl_fd(": command not found", 2);
		ft_free_split(cmd_and_flag);
		error_exit(0);
	}
	if (execve(path, cmd_and_flag, env) == -1)
	{
		free(path);
		ft_free_split(cmd_and_flag);
		error_exit(1);
	}
}

// Run cmd1
static void	child(char **argv, int *pipe_fd, char **env)
{
	int	fd;

	close (pipe_fd[0]);
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
	{
		ft_putstr_fd(argv[1], 2);
		ft_putstr_fd(": ", 2);
		error_exit(1);
	}
	dup2(fd, 0);
	dup2(pipe_fd[1], 1);
	execute_cmd(argv[2], env);
}

// Run cmd2
static void	parent(char **argv, int *pipe_fd, char **env)
{
	int	fd;

	close (pipe_fd[1]);
	fd = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (fd == -1)
		error_exit(1);
	dup2(pipe_fd[0], 0);
	dup2(fd, 1);
	execute_cmd(argv[3], env);
}

int	main(int argc, char **argv, char **env)
{
	pid_t	pid;
	int		pipe_fd[2];

	if (argc != 5)
	{
		ft_putendl_fd("Usage :file1 cmd1 cmd2 file2\n", 2);
		error_exit(0);
	}
	if (pipe(pipe_fd) == -1)
		error_exit(1);
	pid = fork();
	if (pid == -1)
		error_exit(1);
	if (pid == 0)
		child(argv, pipe_fd, env);
	else
	{
		wait(NULL);
		parent(argv, pipe_fd, env);
	}
}
