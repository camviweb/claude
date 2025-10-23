/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 11:48:31 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/23 18:38:09 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// TODO: add pipe and fork error handling
// if (pipe(ctx->cur_fd) == -1)
// return (GENERAL_ERR);
// if (ctx->pids[i] < 0)
// 	return (GENERAL_ERR);
int	execute_pipeline_command(t_pipeline *ctx, t_cmd *cmd, int i,
		t_claude *claude)
{
	if (i < ctx->cmd_count - 1)
	{
		pipe(ctx->cur_fd);
	}
	ctx->pids[i] = fork();
	if (ctx->pids[i] == 0)
	{
		if (setup_child(ctx, i))
			return (GENERAL_ERR);
		exec_child(cmd, i, claude);
	}
	return (SUCCESS);
}

int	clean_fd(t_pipeline *ctx, int i)
{
	if (i > 0)
		close(ctx->prev_fd_in);
	if (i < ctx->cmd_count - 1)
	{
		close(ctx->cur_fd[1]);
		return (ctx->cur_fd[0]);
	}
	return (-1);
}

// NOTE: has to return exit code of last cmd in child process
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
		if (execute_pipeline_command(&ctx, current, i, claude))
			return (free(ctx.pids), GENERAL_ERR);
		ctx.prev_fd_in = clean_fd(&ctx, i);
		current = current->next;
		i++;
	}
	return (wait_for_children(&ctx));
}
