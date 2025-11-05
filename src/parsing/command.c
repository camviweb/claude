/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 12:52:37 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/05 16:30:54 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	init_cmd(t_cmd *cmd)
{
	cmd->infile = NULL;
	cmd->input_fd = 0;
	cmd->output_fd = 1;
	cmd->heredoc_delim = NULL;
	cmd->heredoc_quoted = 0;
	cmd->append = 0;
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
		return (free(new), NULL);
	new->argv[0] = NULL;
	new->outfile = malloc(sizeof(char *));
	if (!new->outfile)
		return (free(new->argv), free(new), NULL);
	new->outfile[0] = NULL;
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

t_cmd	*free_cmds(t_cmd *cmds)
{
	t_cmd	*tmp;

	while (cmds)
	{
		tmp = cmds->next;
		if (cmds->argv)
			ft_free(cmds->argv);
		if (cmds->outfile)
			ft_free(cmds->outfile);
		if (cmds->infile)
			free(cmds->infile);
		if (cmds->heredoc_delim)
			free(cmds->heredoc_delim);
		free(cmds);
		cmds = tmp;
	}
	return (NULL);
}

int	outfile_already_exist(char *outfile, t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd->outfile[i])
	{
		if (!ft_strcmp(outfile, cmd->outfile[i]))
			return (1);
		i++;
	}
	return (0);
}
