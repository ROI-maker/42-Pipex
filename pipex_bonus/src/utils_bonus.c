/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sclaeys <sclaeys@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 01:09:44 by sclaeys           #+#    #+#             */
/*   Updated: 2025/09/28 14:24:47 by sclaeys          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../pipex_bonus.h"

void	error_exit(int ft_error)
{
	if (ft_error)
		ft_putendl_fd(strerror(errno), 2);
	exit(EXIT_FAILURE);
}

void	ft_free_split(char **split)
{
	int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free (split);
}

//Look for the PATH environment variable
static char	*ft_getenv(char *path, char **env)
{
	int		i;
	size_t	len;

	i = 0;
	len = ft_strlen(path);
	while (env[i])
	{
		if (ft_strncmp(env[i], path, len) == 0 && env[i][len] == '=')
			return (env[i] + len + 1);
		i++;
	}
	return (NULL);
}

//Test all paths by adding /cmd with access.
char	*find_executable_path(char *cmd, char **env)
{
	char	**directories;
	char	*candidate;
	char	*tmp;
	int		i;

	tmp = ft_getenv("PATH", env);
	directories = ft_split(tmp, ':');
	i = 0;
	while (directories[i])
	{
		tmp = ft_strjoin(directories[i], "/");
		candidate = ft_strjoin(tmp, cmd);
		free(tmp);
		if (access(candidate, X_OK) == 0)
		{
			ft_free_split(directories);
			return (candidate);
		}
		free(candidate);
		i++;
	}
	ft_free_split(directories);
	return (NULL);
}
