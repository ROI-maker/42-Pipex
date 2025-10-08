/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   spawn_childs_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sclaeys <sclaeys@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 14:23:59 by sclaeys           #+#    #+#             */
/*   Updated: 2025/10/08 19:45:28 by sclaeys          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../pipex_bonus.h"

static void	close_unused_pipes(int n_cmd, int (*pipes)[2], int i)
{
	int	j;

	j = 0;
	while (j < n_cmd - 1)
	{
		if (j != i)
			close(pipes[j][1]);
		if (j != i - 1)
			close(pipes[j][0]);
		j++;
	}
}

static void	setup_first_child(t_ctx *ctx, int i)
{
	int	fd;

	fd = open(ctx->argv[1], O_RDONLY);
	if (fd == -1)
	{
		ft_putstr_fd(ctx->argv[1], 2);
		ft_putstr_fd(": ", 2);
		error_exit(1);
	}
	dup2(fd, 0);
	dup2(ctx->pipes[i][1], 1);
}

static void	setup_last_child(t_ctx *ctx, int i)
{
	int	fd;

	fd = open(ctx->argv[ctx->argc - 1], O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (fd == -1)
		error_exit(1);
	dup2(ctx->pipes[i - 1][0], 0);
	dup2(fd, 1);
}

static void	setup_middle_child(t_ctx *ctx, int i)
{
	dup2(ctx->pipes[i - 1][0], 0);
	dup2(ctx->pipes[i][1], 1);
}

void	spawn_children(t_ctx *ctx, int i)
{
	pid_t	pid;

	if (i >= ctx->argc - 3)
		return ;
	pid = fork();
	if (pid == -1)
		error_exit(1);
	if (pid == 0)
	{
		if (i == 0)
			setup_first_child(ctx, i);
		else if (i == ctx->argc - 4)
			setup_last_child(ctx, i);
		else
			setup_middle_child(ctx, i);
		close_unused_pipes(ctx->argc - 3, ctx->pipes, i);
		free(ctx->pipes);
		execute_cmd(ctx->argv[i + 2], ctx->env);
	}
	else
		spawn_children(ctx, i + 1);
}
