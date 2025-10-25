/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 12:09:22 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 13:29:44 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	copy_argv(char **new_argv, int *new_s_quoted, int *new_d_quoted,
		t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		new_argv[i] = cmd->argv[i];
		new_s_quoted[i] = cmd->argv_s_quoted[i];
		new_d_quoted[i] = cmd->argv_d_quoted[i];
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

void	update_cmd_argv(t_cmd *cmd, char **new_argv, int *new_s_quoted,
		int *new_d_quoted)
{
	free(cmd->argv);
	free(cmd->argv_s_quoted);
	free(cmd->argv_d_quoted);
	cmd->argv = new_argv;
	cmd->argv_s_quoted = new_s_quoted;
	cmd->argv_d_quoted = new_d_quoted;
}

void	remove_empty_unquoted(t_cmd *cmd)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (cmd->argv[i])
	{
		if (cmd->argv[i][0] != '\0' || cmd->argv_d_quoted[i])
		{
			cmd->argv[j] = cmd->argv[i];
			cmd->argv_s_quoted[j] = cmd->argv_s_quoted[i];
			cmd->argv_d_quoted[j] = cmd->argv_d_quoted[i];
			j++;
		}
		else
			free(cmd->argv[i]);
		i++;
	}
	cmd->argv[j] = NULL;
	cmd->argv_s_quoted[j] = 0;
	cmd->argv_d_quoted[j] = 0;
}
