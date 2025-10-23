/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 11:48:19 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/23 12:53:31 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	exec_child(t_cmd *cmd, int i, t_claude *claude)
{
	char	*executable;

	if (setup_child_redirections(cmd))
		exit(GENERAL_ERR);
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

// TO DO : if (cmd->heredoc_delim)
int	setup_input_redirection(t_cmd *cmd)
{
	if (cmd->infile)
	{
		cmd->input_fd = open(cmd->infile, O_RDONLY);
		if (cmd->input_fd < 0)
			return (get_error(cmd->infile), GENERAL_ERR);
		if (dup2(cmd->input_fd, 0) < 0)
			return (close(cmd->input_fd), get_error("dup2"), GENERAL_ERR);
		close(cmd->input_fd);
	}
	return (SUCCESS);
}

int	setup_output_redirection(t_cmd *cmd)
{
	if (cmd->outfile)
	{
		if (cmd->append)
			cmd->output_fd = open(cmd->outfile, O_WRONLY | O_CREAT | O_APPEND,
					0644);
		else
			cmd->output_fd = open(cmd->outfile, O_WRONLY | O_CREAT | O_TRUNC,
					0644);
		if (cmd->output_fd < 0)
			return (get_error(cmd->outfile), GENERAL_ERR);
		if (dup2(cmd->output_fd, 1) < 0)
			return (close(cmd->output_fd), get_error("dup2"), GENERAL_ERR);
		close(cmd->output_fd);
	}
	return (SUCCESS);
}

int	setup_child_redirections(t_cmd *cmd)
{
	if (setup_input_redirection(cmd) || setup_output_redirection(cmd))
		return (GENERAL_ERR);
	return (SUCCESS);
}
