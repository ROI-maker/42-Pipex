/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sclaeys <sclaeys@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 23:29:17 by sclaeys           #+#    #+#             */
/*   Updated: 2025/09/29 16:21:00 by sclaeys          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../pipex_bonus.h"

void	execute_cmd(char *cmd, char **env)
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

static void	close_all_pipes(int n, int (*pipes)[2])
{
	int	i;

	i = 0;
	while (i < n)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
}

static void	create_pipes(int n, int (*pipes)[2])
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (pipe(pipes[i]) == -1)
			error_exit(1);
		i++;
	}
}

static t_ctx	init_ctx(int argc, char **argv, char **env)
{
	t_ctx	ctx;
	int		num_cmds;

	num_cmds = argc - 3;
	ctx.argc = argc;
	ctx.argv = argv;
	ctx.env = env;
	ctx.pipes = malloc (sizeof(int [2]) * (num_cmds - 1));
	if (!ctx.pipes)
		error_exit(0);
	create_pipes(num_cmds - 1, ctx.pipes);
	return (ctx);
}

int	main(int argc, char **argv, char **env)
{
	t_ctx	ctx;
	int		num_cmds;
	int		i;

	if (argc < 5)
	{
		ft_putendl_fd("Usage: ./pipex infile cmd1 cmd2 ...cmdN outfile", 2);
		error_exit(0);
	}
	ctx = init_ctx(argc, argv, env);
	num_cmds = argc - 3;
	spawn_children(&ctx, 0);
	close_all_pipes(num_cmds - 1, ctx.pipes);
	i = 0;
	while (i < num_cmds)
	{
		wait(NULL);
		i++;
	}
	free(ctx.pipes);
	return (0);
}
