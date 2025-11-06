/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:59:01 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/05 15:39:00 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	exec_single_command(t_claude *claude)
{
	int		status;
	int		stdin;
	int		stdout;
	t_cmd	*cmd;

	stdin = dup(0);
	stdout = dup(1);
	cmd = claude->cmds;
	if (cmd->infile || cmd->outfile[0] || cmd->heredoc_delim)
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

// NOTE: has to return "-1" when malloc error
// subfunctions will print the message and set exit code
static int	process_logical(t_token *tokens, t_claude *claude)
{
	t_ast	*ast;

	ast = parse_expression(tokens, claude);
	free_tokens(tokens, NULL);
	if (!ast && claude->exit_code == MALLOC_ERR)
		return (-1);
	if (ast)
	{
		handle_ast(ast, claude);
		if (claude->exit_code == MALLOC_ERR)
			return (-1);
	}
	return (1);
}

// NOTE: has to return "-1" when malloc error
// subfunctions will print the message and set exit code
static int	process_simple(t_token *tokens, t_claude *claude)
{
	claude->cmds = parser(tokens, claude);
	free_tokens(tokens, NULL);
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

// NOTE: has to return "-1" when malloc error
// subfunctions will print the message and set exit code
int	process_input(char *line, t_claude *claude)
{
	t_token	*tokens;

	if (g_signal == SIGINT)
		claude->exit_code = 128 + SIGINT;
	g_signal = 0;
	if (!*line)
		return (1);
	if (open_quote(line, claude))
		return (1);
	add_history(line);
	tokens = lexer(line, claude);
	if (claude->exit_code == MALLOC_ERR && !tokens)
		return (-1);
	if (!tokens)
		return (1);
	if (has_logical_operator(tokens))
		return (process_logical(tokens, claude));
	return (process_simple(tokens, claude));
}
