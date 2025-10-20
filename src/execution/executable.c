/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executable.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 16:42:03 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/22 17:46:18 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*is_direct_executable(char *cmd, t_claude *claude)
char	*is_direct_executable(char *cmd, t_claude *claude)
{
	char	*return_cmd;

	char	*return_cmd;

	if (cmd[0] == '/' || cmd[0] == '.')
	{
		if (access(cmd, X_OK) == 0)
		{
			return_cmd = ft_strdup(cmd);
			if (!return_cmd)
			{
				claude->exit_status = MALLOC_ERR;
				print_error("malloc", "memory exhausted");
				return (NULL);
			}
			return (return_cmd);
		}
		return (NULL);
	}
	return (NULL);
}

char	*free_paths(char **paths)
{
	int	i;

	i = 0;
	while (paths && paths[i])
	{
		free(paths[i]);
		i++;
	}
	free(paths);
	return (NULL);
}

char	*create_full_path(char *cmd, char *path)
{
	char	*full_path;
	char	*tmp;

	tmp = ft_strjoin(path, "/");
	if (!tmp)
		return (NULL);
	full_path = ft_strjoin(tmp, cmd);
	free(tmp);
	if (!full_path)
		return (NULL);
	return (full_path);
}

char	*search_exec_in_paths(char *cmd, char **paths, t_claude *claude)
{
	int		i;
	char	*full_path;

	i = 0;
	while (paths[i])
	{
		full_path = create_full_path(cmd, paths[i]);
		if (!full_path)
		{
			claude->exit_code = MALLOC_ERR;
			print_err("malloc", "memory exhausted");
			return (free_paths(paths));
		}
		if (access(full_path, X_OK) == 0)
		{
			free_paths(paths);
			return (full_path);
		}
		free(full_path);
		i++;
	}
	free_paths(paths);
	return (NULL);
}

char	*find_executable(char *cmd, t_claude *claude)
{
	char	*direct_executable;
	char	*path_val;
	char	**paths;

	if (!cmd || !cmd[0])
		return (NULL);
	direct_executable = is_direct_executable(cmd, claude);
	direct_executable = is_direct_executable(cmd, claude);
	if (direct_executable)
		return (direct_executable);
	if (!direct_executable && claude->exit_status == MALLOC_ERR)
		return (NULL);
	path_val = getenv("PATH");
	if (!path_val || !path_val[0])
		return (NULL);
	if (!path_val[0])
		return (free(path_val), NULL);
	paths = ft_split(path_val, ':');
	free(path_val);
	if (!paths)
	{
		claude->exit_code = MALLOC_ERR;
		print_err("malloc", "memory exhausted");
		return (NULL);
	}
	return (search_exec_in_paths(cmd, paths, claude));
}
