/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 11:47:17 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 15:30:12 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	count_cmds(t_cmd *cmds)
{
	int	len;

	len = 0;
	while (cmds)
	{
		len++;
		cmds = cmds->next;
	}
	return (len);
}

int	init_pipeline(t_pipeline *ctx, t_cmd *cmds)
{
	ctx->prev_fd_in = -1;
	ctx->cmd_count = count_cmds(cmds);
	ctx->pids = malloc(sizeof(pid_t) * ctx->cmd_count);
	if (!ctx->pids)
		return (0);
	return (1);
}

// TO DO: move
int	setup_child(t_pipeline *ctx, int i)
{
	if (i > 0)
	{
		if (dup2(ctx->prev_fd_in, 0) < 0)
			return (close(ctx->prev_fd_in), get_error("dup2"), GENERAL_ERR);
		close(ctx->prev_fd_in);
	}
	if (i < ctx->cmd_count - 1)
	{
		if (dup2(ctx->cur_fd[1], 1) < 0)
			return (close(ctx->cur_fd[0]), close(ctx->cur_fd[1]),
				get_error("dup2"), GENERAL_ERR);
		close(ctx->cur_fd[0]);
		close(ctx->cur_fd[1]);
	}
	return (SUCCESS);
}
