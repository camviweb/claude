/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_build.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 00:00:00 by bergun            #+#    #+#             */
/*   Updated: 2025/11/02 16:40:32 by canguyen         ###   ########.fr       */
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
