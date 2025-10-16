/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 11:48:19 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/16 17:24:10 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	exec_child(t_cmd *cmd, int i, t_claude *claude)
{
	char	*executable;

	executable = find_executable(cmd->argv[0], claude->env);
	if (!executable)
		printf("command not found");
	(void)i;
	execve(executable, cmd->argv, claude->env);
}

int	wait_for_children(t_pipeline *ctx)
{
	int	status;
	int	i;

	i = 0;
	while (i < ctx->cmd_count)
	{
		waitpid(ctx->pids[i], &status, 0);
		i++;
	}
	return (status);
}
