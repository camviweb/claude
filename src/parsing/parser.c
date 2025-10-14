/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 18:04:11 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/14 22:55:21 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_token	*handle_redirection(t_token *tokens, t_cmd *cmd, t_claude *claude)
{
	if (tokens->type == INPUT)
		return (process_input_redirection(tokens, cmd, claude));
	else if (tokens->type == HEREDOC)
		return (process_heredoc(tokens, cmd, claude));
	else if (tokens->type == OUTPUT)
		return (process_output_redirection(tokens, cmd, claude));
	else
		return (process_append(tokens, cmd, claude));
}

t_token	*populate_cmd(t_token *tokens, t_cmd *cmd, t_claude *claude)
{
	while (tokens && tokens->type != PIPE)
	{
		if (tokens->type == INPUT || tokens->type == HEREDOC
			|| tokens->type == OUTPUT || tokens->type == APPEND)
			tokens = handle_redirection(tokens, cmd, claude);
		else
		{
			// add_arg(cmd);
			tokens = tokens->next;
		}
	}
	return (tokens);
}

t_cmd	*parser(t_token *tokens, t_claude *claude)
{
	t_cmd	*cmds;
	t_cmd	*new;

	cmds = NULL;
	while (tokens && tokens->type != PIPE)
	{
		new = create_cmd();
		if (!new)
		{
			claude->exit_status = MALLOC_ERR;
			return (free_cmds(cmds));
		}
		tokens = populate_cmd(tokens, cmds, claude);
		if (!tokens)
			return (free_cmds(cmds));
		add_cmd(&cmds, new);
		if (tokens && tokens->type == PIPE)
			tokens = tokens->next;
	}
	return (cmds);
}
