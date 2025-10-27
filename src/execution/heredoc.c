/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 00:00:00 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/27 00:00:00 by canguyen         ###   ########.fr       */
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

static void	print_heredoc_warning(char *delim)
{
	ft_putstr_fd("claude: warning: here-document delimited by \
end-of-file (wanted `", 2);
	ft_putstr_fd(delim, 2);
	ft_putstr_fd("')\n", 2);
}

static int	handle_heredoc_line(char *line, t_cmd *cmd)
{
	if (!line || g_signal == SIGINT)
	{
		if (!line)
			print_heredoc_warning(cmd->heredoc_delim);
		if (g_signal == SIGINT)
			return (GENERAL_ERR);
		return (SUCCESS);
	}
	if (!ft_strcmp(line, cmd->heredoc_delim))
		return (SUCCESS);
	return (-1);
}

int	read_heredoc(t_cmd *cmd, int in_fd, t_claude *claude)
{
	char	*line;
	int		result;

	g_signal = 0;
	while (1)
	{
		line = readline("> ");
		result = handle_heredoc_line(line, cmd);
		if (result >= 0)
			return (free(line), result);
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
