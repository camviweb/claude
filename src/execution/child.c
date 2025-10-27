/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 11:48:19 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 19:12:38 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// NOTE: has to exit with exit_code for wait_for_children
void	exec_child(t_cmd *cmd, int i, t_claude *claude)
{
	char	*executable;
	int		error;

	reset_signals_for_child();
	error = setup_child_redirections(cmd, claude);
	if (error)
		exit(error);
	if (!cmd->argv[0])
		exit(SUCCESS);
	if (is_builtin(cmd->argv[0]))
		exit(exec_builtin(cmd, claude));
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
	exit(GENERAL_ERR);
}

int	wait_for_children(t_pipeline *ctx)
{
	int	status;
	int	last_status;
	int	i;

	i = 0;
	last_status = 0;
	while (i < ctx->cmd_count)
	{
		waitpid(ctx->pids[i], &status, 0);
		if (i == ctx->cmd_count - 1)
		{
			if (WIFEXITED(status))
				last_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
			{
				last_status = 128 + WTERMSIG(status);
				if (WTERMSIG(status) == SIGQUIT)
					ft_putstr_fd("Quit (core dumped)\n", 2);
			}
		}
		i++;
	}
	free(ctx->pids);
	return (last_status);
}

int	setup_child_redirections(t_cmd *cmd, t_claude *claude)
{
	int	in_error;
	int	out_error;

	in_error = setup_input_redirection(cmd, claude);
	out_error = setup_output_redirection(cmd);
	if (in_error)
		return (in_error);
	else if (out_error)
		return (out_error);
	return (SUCCESS);
}
