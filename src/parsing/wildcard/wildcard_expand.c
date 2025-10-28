/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_expand.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bergun <bergun@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 00:00:00 by bergun            #+#    #+#             */
/*   Updated: 2025/10/27 00:00:00 by bergun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static char	**create_single_result(char *pattern, t_claude *claude)
{
	char	**result;

	result = malloc(sizeof(char *) * 2);
	if (!result)
		return (claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), NULL);
	result[0] = ft_strdup(pattern);
	if (!result[0])
		return (free(result), claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), NULL);
	result[1] = NULL;
	return (result);
}

char	**expand_wildcard(char *pattern, t_claude *claude)
{
	int	count;

	if (!has_wildcard(pattern))
		return (create_single_result(pattern, claude));
	count = count_matches(pattern);
	if (count == 0)
		return (create_single_result(pattern, claude));
	return (get_matches(pattern, count, claude));
}

static int	allocate_new_arrays(t_cmd *cmd, int total, t_claude *claude)
{
	cmd->argv = malloc(sizeof(char *) * (total + 1));
	if (!cmd->argv)
		return (claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), 0);
	cmd->argv_s_quoted = malloc(sizeof(int) * (total + 1));
	if (!cmd->argv_s_quoted)
		return (free(cmd->argv), claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), 0);
	cmd->argv_d_quoted = malloc(sizeof(int) * (total + 1));
	if (!cmd->argv_d_quoted)
		return (free(cmd->argv), free(cmd->argv_s_quoted),
			claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), 0);
	return (1);
}

static void	fill_new_argv(t_cmd *cmd, char ***expanded, int argc)
{
	int	i;
	int	j;
	int	k;

	i = 0;
	k = 0;
	while (i < argc)
	{
		j = 0;
		while (expanded[i][j])
		{
			cmd->argv[k] = expanded[i][j];
			cmd->argv_s_quoted[k] = 0;
			cmd->argv_d_quoted[k] = 0;
			k++;
			j++;
		}
		i++;
	}
	cmd->argv[k] = NULL;
	cmd->argv_s_quoted[k] = 0;
	cmd->argv_d_quoted[k] = 0;
}

int	build_new_argv(t_cmd *cmd, char ***expanded, int argc, t_claude *claude)
{
	int	total;

	total = count_expanded_args(expanded, argc);
	if (!allocate_new_arrays(cmd, total, claude))
		return (0);
	fill_new_argv(cmd, expanded, argc);
	return (1);
}
