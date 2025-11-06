/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 12:31:21 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/06 13:08:02 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// NOTE: has to return exit code AND print error if needed
int	setup_input_redirection(t_cmd *cmd, t_claude *claude)
{
	if (cmd->heredoc_delim)
	{
		if (cmd->input_fd != 0)
			close(cmd->input_fd);
		cmd->input_fd = handle_heredoc(cmd, claude);
		if (cmd->input_fd < 0)
			return (MALLOC_ERR);
		if (dup2(cmd->input_fd, 0) < 0)
			return (close(cmd->input_fd), get_error("dup2"), GENERAL_ERR);
		close(cmd->input_fd);
	}
	else if (cmd->infile)
	{
		if (cmd->input_fd != 0)
			close(cmd->input_fd);
		cmd->input_fd = open(cmd->infile, O_RDONLY);
		if (cmd->input_fd < 0)
			return (get_error(cmd->infile), GENERAL_ERR);
		if (dup2(cmd->input_fd, 0) < 0)
			return (close(cmd->input_fd), get_error("dup2"), GENERAL_ERR);
		close(cmd->input_fd);
	}
	return (SUCCESS);
}

// NOTE: has to return exit code AND print error if needed
int	setup_output_redirection(t_cmd *cmd)
{
	int	i;

	i = 0;
	if (cmd->outfile[0])
	{
		while (cmd->outfile[i])
		{
			if (cmd->output_fd != 1)
				close(cmd->output_fd);
			if (cmd->append[i])
				cmd->output_fd = open(cmd->outfile[i],
						O_WRONLY | O_CREAT | O_APPEND, 0644);
			else
				cmd->output_fd = open(cmd->outfile[i],
						O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (cmd->output_fd < 0)
				return (get_error(cmd->outfile[i]), GENERAL_ERR);
			i++;
		}
		if (dup2(cmd->output_fd, 1) < 0)
			return (close(cmd->output_fd), get_error("dup2"), GENERAL_ERR);
		close(cmd->output_fd);
	}
	return (SUCCESS);
}
