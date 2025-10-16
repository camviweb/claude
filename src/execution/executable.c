/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executable.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 16:42:03 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/16 17:00:27 by canguyen         ###   ########.fr       */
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

char	*find_executable(char *cmd, char **env)
{
	char	*direct_executable;

	direct_executable = is_direct_executable(cmd);
	if (direct_executable)
		return (direct_executable);
	return (NULL);
}
