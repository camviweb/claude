/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:59:01 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/26 00:21:49 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// NOTE: external ? catch reset error ?
int	exec_single_command(t_claude *claude)
{
	int		status;
	int		stdin;
	int		stdout;
	t_cmd	*cmd;

	stdin = dup(0);
	stdout = dup(1);
	cmd = claude->cmds;
	if (cmd->infile || cmd->outfile || cmd->heredoc_delim)
	{
		status = setup_child_redirections(cmd, claude);
		if (status)
			return (reset_redirections(stdin, stdout), status);
	}
	status = exec_builtin(cmd, claude);
	reset_redirections(stdin, stdout);
	return (status);
}

int	exec_cmds(t_claude *claude)
{
	t_cmd	*cmd;

	cmd = claude->cmds;
	if (!cmd->next && cmd->argv[0] && is_builtin(cmd->argv[0]))
		return (exec_single_command(claude));
	else
		return (execute_pipeline(claude));
}

// NOTE: has to return if malloc error AND set exit_code
// subfunctions will print the message AND set exit_code
void	handle_cmds(t_claude *claude)
{
	t_cmd	*current;

	current = claude->cmds;
	while (current)
	{
		if (cmd_expander(current, claude))
		{
			free_cmds(claude->cmds);
			claude->cmds = NULL;
			return ;
		}
		current = current->next;
	}
	claude->exit_code = exec_cmds(claude);
	free_cmds(claude->cmds);
	claude->cmds = NULL;
}

// for debug
// print_tokens(tokens);
// print_cmds(claude->cmds);
int	process_input(char *line, t_claude *claude)
{
	t_token	*tokens;

	if (!*line)
		return (1);
	if (open_quote(line, claude))
		return (1);
	add_history(line);
	tokens = lexer(line, claude);
	if (!tokens && claude->exit_code == MALLOC_ERR)
		return (-1);
	if (!tokens)
		return (1);
	claude->cmds = parser(tokens, claude);
	free_tokens(tokens);
	if (!claude->cmds && claude->exit_code == MALLOC_ERR)
		return (-1);
	if (claude->cmds)
	{
		handle_cmds(claude);
		if (claude->exit_code == MALLOC_ERR)
			return (-1);
	}
	return (1);
}
