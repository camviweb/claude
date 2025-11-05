/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:59:24 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/05 15:49:03 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_tokens(t_token *head)
{
	t_token	*tmp;

	tmp = head;
	while (tmp)
	{
		printf("type = %d, val = %s\n", tmp->type, tmp->val);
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
		i = -1;
		while (tmp->argv && tmp->argv[++i])
			printf("argv[%d] = %s\n", i, tmp->argv[i]);
		i = 0;
		while (tmp->outfile && tmp->outfile[i])
		{
			printf("outfile[%d] = %s, output_fd = %d\n", i, tmp->outfile[i],
				tmp->output_fd);
			i++;
		}
		printf("infile = %s, input_fd = %d\n", tmp->infile, tmp->input_fd);
		printf("heredoc_delim = %s\n--\n", tmp->heredoc_delim);
		tmp = tmp->next;
		count++;
	}
}
