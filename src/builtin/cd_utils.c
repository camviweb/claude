/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 18:43:27 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/27 20:03:40 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_cd_error(char *path)
{
	ft_putstr_fd("claude: cd: ", 2);
	ft_putstr_fd(path, 2);
	ft_putstr_fd(": ", 2);
	perror(NULL);
}

int	get_path(char **path, t_cmd *cmd, char *old_pwd, t_claude *claude)
{
	int	ret;

	if (!cmd->argv[1])
	{
		ret = get_home_path(path, claude);
		if (ret)
		{
			if (*path)
				free(*path);
			return (free(old_pwd), ret);
		}
	}
	else
	{
		*path = ft_strdup(cmd->argv[1]);
		if (!*path)
			return (free(old_pwd), MALLOC_ERR);
	}
	return (SUCCESS);
}
