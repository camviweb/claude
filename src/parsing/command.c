/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 12:52:37 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/02 18:15:20 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	init_cmd(t_cmd *cmd)
{
	cmd->infile = NULL;
	cmd->input_fd = 0;
	cmd->outfile = NULL;
	cmd->output_fd = 1;
	cmd->next = NULL;
}

t_cmd	*create_cmd(void)
{
	t_cmd	*new;

	new = malloc(sizeof(t_cmd));
	if (!new)
		return (NULL);
	new->argv = malloc(sizeof(char *));
	if (!new->argv)
	{
		free(new);
		return (NULL);
	}
	new->argv[0] = NULL;
	init_cmd(new);
	return (new);
}

void	add_cmd(t_cmd **cmd, t_cmd *new)
{
	t_cmd	*current;

	if (!*cmd)
	{
		*cmd = new;
		return ;
	}
	current = *cmd;
	while (current->next)
		current = current->next;
	current->next = new;
}
