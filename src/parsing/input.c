/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:59:01 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/02 13:39:25 by canguyen         ###   ########.fr       */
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

int	open_quote(char *line)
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
		return (1);
	}
	return (0);
}

// check expected exit after open quote
int	process_input(char *line)
{
	t_token	*tokens;
	t_cmd	*cmds;

	if (!*line)
		return (1);
	printf("Line given: %s\n", line);
	if (open_quote(line))
		return (1);
	add_history(line);
	tokens = lexer(line);
	if (!tokens)
	{
		printf("tokens undefined\n");
		return (0);
	}
	print_tokens(tokens);
	cmds = parser(tokens);
	free_tokens(tokens);
	if (!cmds)
	{
		printf("cmds undefined\n");
		return (0);
	}
	return (1);
}
