/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 12:09:22 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/05 15:24:53 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	copy_strarr(char **new_arr, char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		new_arr[i] = arr[i];
		i++;
	}
}

int	reallocate_strarr(int count, char ***new_arr)
{
	*new_arr = malloc(sizeof(char *) * (count + 2));
	if (!*new_arr)
		return (0);
	return (1);
}

void	remove_empty_unquoted(t_cmd *cmd)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (cmd->argv[i])
	{
		if (cmd->argv[i][0] == '\0')
		{
			free(cmd->argv[i]);
			cmd->argv[i] = NULL;
		}
		else
		{
			cmd->argv[j++] = cmd->argv[i];
		}
		i++;
	}
	cmd->argv[j] = NULL;
}
