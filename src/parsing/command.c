/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 12:52:37 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 13:28:12 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	init_cmd(t_cmd *cmd)
{
	cmd->infile = NULL;
	cmd->infile_s_quoted = 0;
	cmd->input_fd = 0;
	cmd->outfile = NULL;
	cmd->outfile_s_quoted = 0;
	cmd->output_fd = 1;
	cmd->heredoc_delim = NULL;
	cmd->heredoc_s_quoted = 0;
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
	new->argv_s_quoted = malloc(sizeof(int));
	if (!new->argv_s_quoted)
		return (free(new->argv), free(new), NULL);
	new->argv_s_quoted[0] = 0;
	new->argv_d_quoted = malloc(sizeof(int));
	if (!new->argv_d_quoted)
		return (free(new->argv_s_quoted), free(new->argv), free(new), NULL);
	new->argv_d_quoted[0] = 0;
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

void	free_cmd_argv(t_cmd *cmd)
{
	int	i;

	i = 0;
	if (!cmd->argv)
		return ;
	while (cmd->argv[i])
	{
		free(cmd->argv[i]);
		i++;
	}
	free(cmd->argv);
	free(cmd->argv_s_quoted);
	free(cmd->argv_d_quoted);
}

t_cmd	*free_cmds(t_cmd *cmds)
{
	t_cmd	*tmp;

	while (cmds)
	{
		tmp = cmds->next;
		free_cmd_argv(cmds);
		if (cmds->infile)
			free(cmds->infile);
		if (cmds->outfile)
			free(cmds->outfile);
		if (cmds->heredoc_delim)
			free(cmds->heredoc_delim);
		free(cmds);
		cmds = tmp;
	}
	return (NULL);
}
