/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   append.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 12:37:07 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/06 13:09:58 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	copy_intarr(int *new_arr, int *arr, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		new_arr[i] = arr[i];
		i++;
	}
}

int	reallocate_intarr(int count, int **new_arr)
{
	*new_arr = malloc(sizeof(int) * (count + 1));
	if (!*new_arr)
		return (0);
	return (1);
}

int	handle_append_arr(int append, int count, t_cmd *cmd, t_claude *claude)
{
	int	*new_append;

	if (!reallocate_intarr(count, &new_append))
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), MALLOC_ERR);
	if (count > 0)
		copy_intarr(new_append, cmd->append, count);
	new_append[count] = append;
	if (cmd->append)
		free(cmd->append);
	cmd->append = new_append;
	return (0);
}
