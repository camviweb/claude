/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:59:24 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 23:37:57 by canguyen         ###   ########.fr       */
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

void	print_tokens(t_token *head)
{
	t_token	*tmp;

	tmp = head;
	while (tmp)
	{
		printf("type = %d, val = %s, was_single_quote = %d\n", tmp->type,
			tmp->val, tmp->was_single_quote);
		tmp = tmp->next;
	}
}

void	print_cmds(t_cmd *cmds)
{
	t_cmd	*tmp;
	int		i;
	int		count;

	count = 0;
	tmp = cmds;
	while (tmp)
	{
		printf("command %d\n--\n", count + 1);
		i = 0;
		while (tmp->argv && tmp->argv[i])
		{
			printf("argv[%d] = %s\n", i, tmp->argv[i]);
			i++;
		}
		printf("infile = %s, input_fd = %d\n", tmp->infile, tmp->input_fd);
		printf("outfile = %s, output_fd = %d\n", tmp->outfile, tmp->output_fd);
		printf("heredoc_delim = %s\n\n", tmp->heredoc_delim);
		tmp = tmp->next;
		count++;
	}
}
