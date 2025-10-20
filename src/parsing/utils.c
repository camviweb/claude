/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:59:24 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/16 16:28:32 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_whitespace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f'
		|| c == '\r');
}

int	is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

int	is_quote(char c)
{
	return (c == '\'' || c == '\"');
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
