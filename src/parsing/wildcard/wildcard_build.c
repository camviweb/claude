/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_build.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bergun <bergun@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 00:00:00 by bergun            #+#    #+#             */
/*   Updated: 2025/10/27 00:00:00 by bergun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

int	count_expanded_args(char ***expanded, int argc)
{
	int	i;
	int	j;
	int	total;

	total = 0;
	i = 0;
	while (i < argc)
	{
		j = 0;
		while (expanded[i][j])
		{
			total++;
			j++;
		}
		i++;
	}
	return (total);
}

void	free_expanded_arrays(char ***expanded, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		free(expanded[i]);
		i++;
	}
	free(expanded);
}

void	cleanup_old_argv(char **old_argv, int *old_sq, int *old_dq)
{
	int	i;

	i = 0;
	while (old_argv[i])
	{
		free(old_argv[i]);
		i++;
	}
	free(old_argv);
	free(old_sq);
	free(old_dq);
}
