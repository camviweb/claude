/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 18:04:11 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/14 17:57:02 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	handle_redirection(t_token **tokens, t_cmd *cmd)
{
	if ((*tokens)->type == INPUT)
		return (process_input_redirection(tokens, cmd));
	// else if (tokens->type == HEREDOC)
	// 	process_heredoc();
	// else if (tokens->type == OUTPUT)
	// 	process_output_redirection();
	// else
	// 	process_append();
	return (0);
}

t_token	*populate_cmd(t_token **tokens, t_cmd *cmd, int *error)
{
	while (*tokens && (*tokens)->type != PIPE)
	{
		if ((*tokens)->type == INPUT || (*tokens)->type == HEREDOC
			|| (*tokens)->type == OUTPUT || (*tokens)->type == APPEND)
			*error = handle_redirection(tokens, cmd);
		// else
		// 	add_arg(cmd);
		// *tokens = (*tokens)->next;
	}
	return (*tokens);
}

t_cmd	*parser(t_token **tokens)
{
	t_cmd *cmds;
	t_cmd *new;
	int error;

	error = 0;
	cmds = NULL;
	while (*tokens)
	{
		new = create_cmd();
		if (!new)
			return (NULL);
		*tokens = populate_cmd(tokens, cmds, &error);
		if (error)
			return (free_cmds(cmds));
		add_cmd(&cmds, new);
		if ((*tokens) && (*tokens)->type == PIPE)
			*tokens = (*tokens)->next;
	}
	return (cmds);
}