/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 15:37:48 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/06 13:10:15 by canguyen         ###   ########.fr       */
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
	int	count;

	count = 0;
	while (cmd->outfile[count])
		count++;
	tokens = tokens->next;
	if (!tokens)
		return (claude->exit_code = SYNTAX_ERR, claude->stop = 1,
			print_syntax_err("newline"), NULL);
	if (tokens->type != WORD)
	{
		claude->exit_code = SYNTAX_ERR;
		claude->stop = 1;
		print_syntax_err(tokens->val);
		return (NULL);
	}
	if (handle_append_arr(0, count, cmd, claude))
		return (NULL);
	return (handle_outfile_arr(tokens, count, cmd, claude));
}

t_token	*handle_outfile_arr(t_token *tokens, int count, t_cmd *cmd,
		t_claude *claude)
{
	char	**new_outfile;

	if (!reallocate_strarr(count, &new_outfile))
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), NULL);
	copy_strarr(new_outfile, cmd->outfile);
	new_outfile[count] = ft_strdup(tokens->val);
	if (!new_outfile[count])
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), ft_free(new_outfile), NULL);
	new_outfile[count + 1] = NULL;
	free(cmd->outfile);
	cmd->outfile = new_outfile;
	return (tokens->next);
}

t_token	*process_append(t_token *tokens, t_cmd *cmd, t_claude *claude)
{
	int	count;

	count = 0;
	while (cmd->outfile[count])
		count++;
	tokens = tokens->next;
	if (!tokens)
		return (claude->exit_code = SYNTAX_ERR, claude->stop = 1,
			print_syntax_err("newline"), NULL);
	if (tokens->type != WORD)
	{
		claude->exit_code = SYNTAX_ERR;
		claude->stop = 1;
		print_syntax_err(tokens->val);
		return (NULL);
	}
	if (handle_append_arr(1, count, cmd, claude))
		return (NULL);
	return (handle_outfile_arr(tokens, count, cmd, claude));
}
