/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 12:09:22 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/22 14:22:17 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	copy_argv(char **new_argv, int *new_s_quoted, int *new_quoted, t_cmd *cmd,
		int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		new_argv[i] = cmd->argv[i];
		new_s_quoted[i] = cmd->argv_s_quoted[i];
		new_quoted[i] = cmd->argv_quoted[i];
		i++;
	}
}

int	reallocate_argv(int count, char ***new_argv, int **new_s_quoted,
		int **new_quoted)
{
	*new_argv = malloc(sizeof(char *) * (count + 2));
	if (!*new_argv)
		return (0);
	*new_s_quoted = malloc(sizeof(int) * (count + 2));
	if (!*new_s_quoted)
		return (free(*new_argv), 0);
	*new_quoted = malloc(sizeof(int) * (count + 2));
	if (!*new_quoted)
		return (free(*new_s_quoted), free(*new_argv), 0);
	return (1);
}
