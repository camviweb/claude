/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bergun <bergun@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 23:45:00 by bergun            #+#    #+#             */
/*   Updated: 2025/10/25 23:45:00 by bergun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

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

int	has_logical_operators(t_token *tokens)
{
	t_token	*current;

	current = tokens;
	while (current)
	{
		if (current->type == AND || current->type == OR
			|| current->type == LPAREN || current->type == RPAREN)
			return (1);
		current = current->next;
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
	claude->exit_code = execute_pipeline(claude);
	free_cmds(claude->cmds);
	claude->cmds = NULL;
}
