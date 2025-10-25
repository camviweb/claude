/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 12:31:21 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/24 21:15:42 by canguyen         ###   ########.fr       */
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
			return (MALLOC_ERR);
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

int	read_heredoc(t_cmd *cmd, int in_fd, t_claude *claude)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			ft_putstr_fd("claude: warning: here-document delimited by \
end-of-file (wanted `", 2);
			ft_putstr_fd(cmd->heredoc_delim, 2);
			ft_putstr_fd("')\n", 2);
			break ;
		}
		if (!ft_strcmp(line, cmd->heredoc_delim))
		{
			free(line);
			break ;
		}
		if (process_heredoc_input(line, cmd, in_fd, claude) == MALLOC_ERR)
			return (free(line), MALLOC_ERR);
		free(line);
	}
	return (SUCCESS);
}

int	handle_heredoc(t_cmd *cmd, t_claude *claude)
{
	int	heredoc_fd[2];
	int	error;

	if (pipe(heredoc_fd) < 0)
		return (get_error("cannot create pipe"), -1);
	error = read_heredoc(cmd, heredoc_fd[1], claude);
	close(heredoc_fd[1]);
	if (error)
		return (close(heredoc_fd[0]), -1);
	return (heredoc_fd[0]);
}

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
	if (cmd->outfile)
	{
		if (cmd->output_fd != 1)
			close(cmd->output_fd);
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

// NOTE: For redirection-only commands (no command to execute)
// Validate redirections without dup2
int	validate_redirections(t_cmd *cmd)
{
	int	fd;

	if (cmd->infile)
	{
		fd = open(cmd->infile, O_RDONLY);
		if (fd < 0)
			return (get_error(cmd->infile), GENERAL_ERR);
		close(fd);
	}
	if (cmd->outfile)
	{
		if (cmd->append)
			fd = open(cmd->outfile, O_WRONLY | O_CREAT | O_APPEND, 0644);
		else
			fd = open(cmd->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd < 0)
			return (get_error(cmd->outfile), GENERAL_ERR);
		close(fd);
	}
	return (SUCCESS);
}
