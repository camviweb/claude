/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_expand.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 00:00:00 by bergun            #+#    #+#             */
/*   Updated: 2025/11/02 16:42:11 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

char	**expand_wildcard(char *pattern, t_claude *claude)
{
	int	count;

	count = count_matches(pattern);
	if (!count)
		return (create_single_result(pattern, claude));
	return (get_matches(pattern, count, claude));
}

static int	allocate_new_arrays(t_cmd *cmd, int total, t_claude *claude)
{
	cmd->argv = malloc(sizeof(char *) * (total + 1));
	if (!cmd->argv)
		return (claude->exit_code = MALLOC_ERR,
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
			k++;
			j++;
		}
		i++;
	}
	cmd->argv[k] = NULL;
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
