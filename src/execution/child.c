/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 11:48:19 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/28 11:13:37 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	cleanup_child_and_exit(t_claude *claude, t_pipeline *ctx, int exit_code)
{
	if (claude->cmds)
		free_cmds(claude->cmds);
	if (claude->env)
		ft_free(claude->env);
	if (claude->exported)
		ft_free(claude->exported);
	if (ctx && ctx->pids)
		free(ctx->pids);
	exit(exit_code);
}

// NOTE: has to exit with exit_code for wait_for_children
void	exec_child(t_cmd *cmd, int i, t_claude *claude, t_pipeline *ctx)
{
	char	*executable;
	int		error;

	reset_signals_for_child();
	error = setup_child_redirections(cmd, claude);
	if (error)
		cleanup_child_and_exit(claude, ctx, error);
	if (!cmd->argv[0])
		cleanup_child_and_exit(claude, ctx, SUCCESS);
	if (is_builtin(cmd->argv[0]))
		cleanup_child_and_exit(claude, ctx, exec_builtin(cmd, claude));
	executable = find_executable(cmd->argv[0], claude);
	if (!executable && claude->exit_code == MALLOC_ERR)
		cleanup_child_and_exit(claude, ctx, MALLOC_ERR);
	if (!executable)
	{
		print_err(cmd->argv[0], "command not found");
		cleanup_child_and_exit(claude, ctx, NOTFOUND_ERR);
	}
	(void)i;
	execve(executable, cmd->argv, claude->env);
	free(executable);
	get_error(cmd->argv[0]);
	cleanup_child_and_exit(claude, ctx, GENERAL_ERR);
}

static int	handle_child_status(int status)
{
	int	exit_code;

	exit_code = 0;
	if (WIFEXITED(status))
		exit_code = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		exit_code = 128 + WTERMSIG(status);
		if (WTERMSIG(status) == SIGINT)
			write(1, "\n", 1);
		else if (WTERMSIG(status) == SIGQUIT)
			ft_putstr_fd("Quit (core dumped)\n", 2);
	}
	return (exit_code);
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
			last_status = handle_child_status(status);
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
