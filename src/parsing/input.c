/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:59:01 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/16 13:14:26 by canguyen         ###   ########.fr       */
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
		printf("open quote\n");
		claude->exit_status = SYNTAX_ERR;
		return (1);
	}
	return (0);
}

void	handle_cmds(t_claude *claude)
{
	claude->exit_status = execute_pipeline(claude);
	free_cmds(claude->cmds);
	claude->cmds = NULL;
}

int	process_input(char *line, t_claude *claude)
{
	t_token	*tokens;

	if (!*line)
		return (1);
	if (open_quote(line, claude))
		return (1);
	add_history(line);
	tokens = lexer(line);
	if (!tokens)
	{
		printf("error during lexical analyser (malloc)\n");
		return (-1);
	}
	print_tokens(tokens);
	claude->cmds = parser(tokens, claude);
	print_cmds(claude->cmds);
	free_tokens(tokens);
	if (!claude->cmds && claude->exit_status == MALLOC_ERR)
	{
		printf("error during parsing (malloc)\n");
		return (-1);
	}
	if (claude->cmds)
	{
		handle_cmds(claude);
		if (claude->exit_status == MALLOC_ERR)
			return (-1);
	}
	return (1);
}
