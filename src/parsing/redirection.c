/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 15:37:48 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/05 18:47:20 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_token	*process_input_redirection(t_token *tokens, t_cmd *cmd,
		t_claude *claude)
{
	tokens = tokens->next;
	if (!tokens)
	{
		claude->exit_code = SYNTAX_ERR;
		claude->stop = 1;
		print_syntax_err("newline");
		return (NULL);
	}
	if (tokens->type != WORD)
		return (claude->exit_code = SYNTAX_ERR, claude->stop = 1,
			print_syntax_err(tokens->val), NULL);
	if (cmd->infile)
		free(cmd->infile);
	cmd->infile = ft_strdup(tokens->val);
	if (!cmd->infile)
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), NULL);
	cmd->heredoc_delim = NULL;
	cmd->heredoc_quoted = 0;
	tokens = tokens->next;
	return (tokens);
}

t_token	*process_heredoc(t_token *tokens, t_cmd *cmd, t_claude *claude)
{
	tokens = tokens->next;
	if (!tokens)
	{
		claude->exit_code = SYNTAX_ERR;
		claude->stop = 1;
		print_syntax_err("newline");
		return (NULL);
	}
	if (tokens->type != WORD)
		return (claude->exit_code = SYNTAX_ERR, claude->stop = 1,
			print_syntax_err(tokens->val), NULL);
	if (cmd->heredoc_delim)
		free(cmd->heredoc_delim);
	cmd->heredoc_delim = ft_strdup(tokens->val);
	if (!cmd->heredoc_delim)
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), NULL);
	cmd->infile = NULL;
	tokens = tokens->next;
	return (tokens);
}

t_token	*process_output_redirection(t_token *tokens, t_cmd *cmd,
		t_claude *claude)
{
	int	fd;

	tokens = tokens->next;
	if (!tokens)
		return (claude->exit_code = SYNTAX_ERR, claude->stop = 1,
			print_syntax_err("newline"), NULL);
	if (tokens->type != WORD)
		return (claude->exit_code = SYNTAX_ERR, claude->stop = 1,
			print_syntax_err(tokens->val), NULL);
	if (expand(&tokens->val, claude))
		return (claude->exit_code = MALLOC_ERR, NULL);
	if (has_quote(tokens->val) && remove_quote(&tokens->val, claude))
		return (claude->exit_code = MALLOC_ERR, NULL);
	fd = open(tokens->val, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return (get_error(tokens->val), NULL);
	close(fd);
	if (cmd->outfile)
		free(cmd->outfile);
	cmd->outfile = ft_strdup(tokens->val);
	if (!cmd->outfile)
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), NULL);
	cmd->append = 0;
	return (tokens->next);
}

t_token	*process_append(t_token *tokens, t_cmd *cmd, t_claude *claude)
{
	int	fd;

	tokens = tokens->next;
	if (!tokens)
		return (claude->exit_code = SYNTAX_ERR, claude->stop = 1,
			print_syntax_err("newline"), NULL);
	if (tokens->type != WORD)
		return (claude->exit_code = SYNTAX_ERR, claude->stop = 1,
			print_syntax_err(tokens->val), NULL);
	if (expand(&tokens->val, claude))
		return (claude->exit_code = MALLOC_ERR, NULL);
	if (has_quote(tokens->val) && remove_quote(&tokens->val, claude))
		return (claude->exit_code = MALLOC_ERR, NULL);
	fd = open(tokens->val, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd < 0)
		return (get_error(tokens->val), NULL);
	close(fd);
	if (cmd->outfile)
		free(cmd->outfile);
	cmd->outfile = ft_strdup(tokens->val);
	if (!cmd->outfile)
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), NULL);
	cmd->append = 1;
	return (tokens->next);
}
