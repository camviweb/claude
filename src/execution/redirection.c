/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 12:31:21 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/24 14:23:58 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	process_heredoc_input(char *line, t_cmd *cmd, int in_fd, t_claude *claude)
{
	char	*expanded;

	if (!cmd->heredoc_s_quoted)
	{
		expanded = expand_str(line, claude);
		if (!expanded)
			return (claude->exit_code = MALLOC_ERR, MALLOC_ERR);
		ft_putstr_fd(expanded, in_fd);
		write(in_fd, "\n", 1);
		free(expanded);
	}
	else
	{
		ft_putstr_fd(line, in_fd);
		write(in_fd, "\n", 1);
	}
	return (SUCCESS);
}

// TO DO: catch error
int	read_heredoc(t_cmd *cmd, int in_fd, t_claude *claude)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			ft_putstr_fd("claude: warning: here-document delimited by end-of-file (wanted `", 2);
			ft_putstr_fd(cmd->heredoc_delim, 2);
			ft_putstr_fd("')\n", 2);
			break ;
		}
		if (!ft_strcmp(line, cmd->heredoc_delim))
		{
			free(line);
			break ;
		}
		if (process_heredoc_input(line, cmd, in_fd, claude) < 0)
		{
			free(line);
			return (MALLOC_ERR);
		}
		free(line);
	}
	return (SUCCESS);
}

// TO DO: handle pipe error
int	handle_heredoc(t_cmd *cmd, t_claude *claude)
{
	int	heredoc_fd[2];
	int	error;

	pipe(heredoc_fd);
	error = read_heredoc(cmd, heredoc_fd[1], claude);
	close(heredoc_fd[1]);
	if (error)
		return (close(heredoc_fd[0]), error);
	return (heredoc_fd[0]);
}

// NOTE : having both is possible ?
// NOTE: has to return exit code AND print error if needed
int	setup_input_redirection(t_cmd *cmd, t_claude *claude)
{
	if (cmd->heredoc_delim)
	{
		cmd->input_fd = handle_heredoc(cmd, claude);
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

// NOTE: has to return exit code AND print error if needed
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
