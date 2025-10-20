/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 15:37:48 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/20 14:22:48 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_token	*process_input_redirection(t_token *tokens, t_cmd *cmd,
		t_claude *claude)
{
	tokens = tokens->next;
	if (!tokens || tokens->type != WORD)
	{
		claude->exit_status = SYNTAX_ERR;
		return (NULL);
	}
	cmd->infile = ft_strdup(tokens->val);
	if (!cmd->infile)
	{
		claude->exit_status = MALLOC_ERR;
		print_error("malloc", "memory exhausted");
		return (NULL);
	}
	tokens = tokens->next;
	return (tokens);
}

t_token	*process_heredoc(t_token *tokens, t_cmd *cmd, t_claude *claude)
{
	tokens = tokens->next;
	if (!tokens || tokens->type != WORD)
	{
		claude->exit_status = SYNTAX_ERR;
		return (NULL);
	}
	cmd->heredoc_delim = ft_strdup(tokens->val);
	if (!cmd->heredoc_delim)
	{
		claude->exit_status = MALLOC_ERR;
		print_error("malloc", "memory exhausted");
		return (NULL);
	}
	tokens = tokens->next;
	return (tokens);
}

t_token	*process_output_redirection(t_token *tokens, t_cmd *cmd,
		t_claude *claude)
{
	tokens = tokens->next;
	if (!tokens || tokens->type != WORD)
	{
		claude->exit_status = SYNTAX_ERR;
		return (NULL);
	}
	cmd->outfile = ft_strdup(tokens->val);
	if (!cmd->outfile)
	{
		claude->exit_status = MALLOC_ERR;
		print_error("malloc", "memory exhausted");
		return (NULL);
	}
	tokens = tokens->next;
	return (tokens);
}

t_token	*process_append(t_token *tokens, t_cmd *cmd, t_claude *claude)
{
	tokens = tokens->next;
	if (!tokens || tokens->type != WORD)
	{
		claude->exit_status = SYNTAX_ERR;
		return (NULL);
	}
	cmd->outfile = ft_strdup(tokens->val);
	if (!cmd->outfile)
	{
		claude->exit_status = MALLOC_ERR;
		print_error("malloc", "memory exhausted");
		return (NULL);
	}
	tokens = tokens->next;
	return (tokens);
}
