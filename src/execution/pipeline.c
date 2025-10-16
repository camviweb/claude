/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 11:48:31 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/16 14:01:29 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	execute_pipeline_command(t_pipeline *ctx, t_cmd *cmd, int i,
		t_claude *claude)
{
	if (i < ctx->cmd_count - 1)
	{
		pipe(ctx->cur_fd);
		// if (pipe(ctx->cur_fd) == -1)
		// 	return (GENERAL_ERR);
	}
	ctx->pids[i] = fork();
	// if (ctx->pids[i] < 0)
	// 	return (GENERAL_ERR);
	if (ctx->pids[i] == 0)
	{
		setup_child(ctx, i);
		exec_child(cmd, i, claude);
	}
}

int	clean_fd(t_pipeline *ctx, int i)
{
	if (i > 0)
	{
		close(ctx->prev_fd_in);
	}
	if (i < ctx->cmd_count - 1)
	{
		close(ctx->cur_fd[1]);
		return (ctx->cur_fd[0]);
	}
}

int	execute_pipeline(t_claude *claude)
{
	t_cmd		*current;
	t_pipeline	ctx;
	int			i;

	if (!init_pipeline(&ctx, claude->cmds))
		return (MALLOC_ERR);
	current = claude->cmds;
	i = 0;
	while (current)
	{
		execute_pipeline_command(&ctx, current, i, claude);
		// if (!is_last)
		// {
		// 	prev_fd[0] = cur_fd[0];
		// 	prev_fd[1] = cur_fd[1];
		// }
		current = current->next;
		i++;
	}
	return (wait_for_children(&ctx));
}
