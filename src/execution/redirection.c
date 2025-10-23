/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 12:31:21 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/23 18:04:44 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// TO DO: handle EOF and catch error 
int	read_heredoc(t_cmd *cmd, int in_fd, t_claude *claude)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			// printf("exit\n");
			return (GENERAL_ERR);
		}
		if (!ft_strcmp(line, cmd->heredoc_delim))
		{
			free(line);
			break ;
		}
		if (process_heredoc_input(line, &claude) < 0)
		{
			free(line);
			break ;
		}
		free(line);
	}
	return (SUCCESS);
}

// TO DO: handle pipe error
int	handle_heredoc(t_cmd *cmd, t_claude *claude)
{
	int	heredoc_fd[2];

	read_heredoc() pipe(heredoc_fd);
	return (heredoc_fd[0]);
}

// NOTE : having both is possible ?
int	setup_input_redirection(t_cmd *cmd, t_claude *claude)
{
	if (cmd->heredoc_delim)
	{
		cmd->input_fd = handle_heredoc(cmd, claude);
		// cmd->input_fd = open(cmd->infile, O_RDONLY);
		// if (cmd->input_fd < 0)
		// 	return (get_error(cmd->infile), GENERAL_ERR);
		if (dup2(cmd->input_fd, 0) < 0)
			return (close(cmd->input_fd), get_error("dup2"), GENERAL_ERR);
		close(cmd->input_fd);
	}
	else if (cmd->infile)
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
