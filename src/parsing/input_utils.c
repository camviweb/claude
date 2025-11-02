/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 23:45:00 by bergun            #+#    #+#             */
/*   Updated: 2025/11/02 18:22:06 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// NOTE: has to return 1 when malloc error
// subfunctions will print the message AND set exit_code
int	cmd_expander(t_cmd *cmd, t_claude *claude)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		if (expand(&cmd->argv[i], claude))
			return (1);
		i++;
	}
	remove_empty_unquoted(cmd);
	if (expand_wildcards_in_cmd(cmd, claude))
		return (1);
	if (cmd->infile && expand(&cmd->infile, claude))
		return (1);
	if (cmd->outfile && expand(&cmd->outfile, claude))
		return (1);
	if (quote_remover(cmd, claude))
		return (1);
	return (0);
}

void	count_quotes(int *sq, int *dq, int c)
{
	if (c == '\'' && *dq == 0)
	{
		if (*sq == 1)
			*sq = 0;
		else
			*sq = 1;
	}
	else if (c == '\"' && *sq == 0)
	{
		if (*dq == 1)
			*dq = 0;
		else
			*dq = 1;
	}
}

int	open_quote(char *line, t_claude *claude)
{
	int	sq;
	int	dq;
	int	i;

	sq = 0;
	dq = 0;
	i = 0;
	while (line[i])
	{
		count_quotes(&sq, &dq, line[i]);
		i++;
	}
	if (sq == 1 || dq == 1)
	{
		print_err("syntax error", "unclosed quotes");
		claude->exit_code = SYNTAX_ERR;
		return (1);
	}
	return (0);
}

void	handle_ast(t_ast *ast, t_claude *claude)
{
	if (!ast)
		return ;
	claude->exit_code = execute_ast(ast, claude);
	free_ast(ast);
}

// NOTE: has to return if malloc error AND set exit_code
// subfunctions will print the message AND set exit_code
void	handle_cmds(t_claude *claude)
{
	t_cmd	*current;

	current = claude->cmds;
	// printf("BEFORE EXPANSION\n");
	// print_cmds(current);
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
	// printf("AFTER EXPANSION\n");
	// print_cmds(claude->cmds);
	claude->exit_code = exec_cmds(claude);
	free_cmds(claude->cmds);
	claude->cmds = NULL;
}
