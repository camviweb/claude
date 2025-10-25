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

// NOTE: has to return 1 when malloc error
// subfunctions will print the message AND set exit_code
int	cmd_expander(t_cmd *cmd, t_claude *claude)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		if (!cmd->argv_s_quoted[i] && expand(&cmd->argv[i], claude))
			return (1);
		i++;
	}
	remove_empty_unquoted(cmd);
	if (cmd->infile && !cmd->infile_s_quoted && expand(&cmd->infile, claude))
		return (1);
	if (cmd->outfile && !cmd->outfile_s_quoted)
	{
		if (expand(&cmd->outfile, claude))
			return (1);
	}
	return (0);
}

static int	process_logical(t_token *tokens, t_claude *claude)
{
	t_ast	*ast;

	ast = build_ast(tokens, claude);
	free_tokens(tokens);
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

static int	process_simple(t_token *tokens, t_claude *claude)
{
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
	if (has_logical_operators(tokens))
		return (process_logical(tokens, claude));
	else
		return (process_simple(tokens, claude));
}
