/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 12:09:22 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/02 18:48:07 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	copy_argv(char **new_argv, t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		new_argv[i] = cmd->argv[i];
		i++;
	}
}

int	reallocate_argv(int count, char ***new_argv)
{
	*new_argv = malloc(sizeof(char *) * (count + 2));
	if (!*new_argv)
		return (0);
	return (1);
}

void	update_cmd_argv(t_cmd *cmd, char **new_argv)
{
	free(cmd->argv);
	cmd->argv = new_argv;
}

void	remove_empty_unquoted(t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		if (cmd->argv[i][0] == '\0')
		{
			free(cmd->argv[i]);
			cmd->argv[i] = NULL;
		}
		i++;
	}
}
