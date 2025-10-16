/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executable.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 16:42:03 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/16 19:40:30 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*is_direct_executable(char *cmd)
{
	if (cmd[0] == '/' || cmd[0] == '.')
	{
		if (access(cmd, X_OK) == 0)
			return (cmd);
		return (NULL);
	}
	return (NULL);
}

char	*search_exec_in_paths(char *cmd, char **paths)
{
	int		i;
	char	*full_path;
	char	*tmp;

	i = 0;
	while (paths[i])
	{
		tmp = ft_strjoin(paths[i], "/");
		// add a malloc error
		if (!tmp)
			return (NULL);
		full_path = ft_strjoin(tmp, cmd);
		free(tmp);
		if (access(full_path, X_OK) == 0)
			return (full_path);
		i++;
	}
	return (NULL);
}

char	*find_executable(char *cmd)
{
	char	*direct_executable;
	char	*path_val;
	char	**paths;

	if (!cmd || !cmd[0])
		return (NULL);
	direct_executable = is_direct_executable(cmd);
	if (direct_executable)
		return (direct_executable);
	path_val = getenv("PATH");
	if (!path_val || !path_val[0])
		return (NULL);
	paths = ft_split(path_val, ':');
	if (!paths)
		return (NULL);
	return (search_exec_in_paths(cmd, paths));
}
