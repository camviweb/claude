/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 11:48:19 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/22 22:41:52 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	exec_child(t_cmd *cmd, int i, t_claude *claude)
{
	char	*executable;

	executable = find_executable(cmd->argv[0], claude);
	if (!executable && claude->exit_code == MALLOC_ERR)
		exit(MALLOC_ERR);
	if (!executable)
	{
		print_err(cmd->argv[0], "command not found");
		exit(NOTFOUND_ERR);
	}
	(void)i;
	execve(executable, cmd->argv, claude->env);
	free(executable);
	get_error(cmd->argv[0]);
	exit(1);
}

// TO DO: change return value and catch malloc error ?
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
	free(ctx->pids);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (status);
}
