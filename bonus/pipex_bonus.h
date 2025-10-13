/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sclaeys <sclaeys@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:22:07 by sclaeys           #+#    #+#             */
/*   Updated: 2025/10/13 15:20:59 by sclaeys          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include "../includes/minilib/libft.h"
# include "../includes/minilib/ft_printf/ft_printf.h"

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/types.h>
# include <string.h>
# include <errno.h>

typedef struct s_ctx
{
	int		argc;
	char	**argv;
	char	**env;
	int		(*pipes)[2];
}	t_ctx;

//pipex.c
void	execute_cmd(char *cmd, char **env);

//utils.c
void	error_exit(int ft_error);
void	ft_free_split(char **split);
char	*find_executable_path(char *cmd, char **env);

//spawn_childs.c
void	spawn_children(t_ctx *ctx, int i);

#endif
