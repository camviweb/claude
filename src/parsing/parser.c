/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 18:04:11 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/22 20:29:16 by canguyen         ###   ########.fr       */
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

t_token	*handle_word(t_token *tokens, t_cmd *cmd, t_claude *claude)
{
	char	**new_argv;
	int		*new_s_quoted;
	int		*new_quoted;
	int		count;

	count = 0;
	while (cmd->argv[count])
		count++;
	if (!reallocate_argv(count, &new_argv, &new_s_quoted, &new_quoted))
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), NULL);
	copy_argv(new_argv, new_s_quoted, new_quoted, cmd, count);
	new_argv[count] = ft_strdup(tokens->val);
	if (!new_argv[count])
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), free(new_argv), free(new_s_quoted), free(new_quoted), NULL);
	new_s_quoted[count] = tokens->was_single_quote;
	new_quoted[count] = tokens->was_quoted;
	new_argv[count + 1] = NULL;
	new_s_quoted[count + 1] = 0;
	new_quoted[count + 1] = 0;
	free(cmd->argv);
	free(cmd->argv_s_quoted);
	free(cmd->argv_quoted);
	cmd->argv = new_argv;
	cmd->argv_s_quoted = new_s_quoted;
	cmd->argv_quoted = new_quoted;
	return (tokens->next);
}

t_token	*populate_cmd(t_token *tokens, t_cmd *cmd, t_claude *claude)
{
	while (tokens && tokens->type != PIPE)
	{
		if (tokens->type == INPUT || tokens->type == HEREDOC
			|| tokens->type == OUTPUT || tokens->type == APPEND)
			tokens = handle_redirection(tokens, cmd, claude);
		else
			tokens = handle_word(tokens, cmd, claude);
	}
	return (tokens);
}

int	check_pipe(t_token *tokens)
{
	t_token	*tmp;

	tmp = tokens;
	while (tmp)
	{
		if (tmp->type != PIPE)
			break ;
		tmp = tmp->next;
	}
	if (!tmp)
	{
		print_syntax_err("|");
		return (1);
	}
	return (0);
}

t_cmd	*parser(t_token *tokens, t_claude *claude)
{
	t_cmd	*cmds;
	t_cmd	*new;

	cmds = NULL;
	if (check_pipe(tokens))
		return (claude->exit_code = SYNTAX_ERR, NULL);
	while (tokens)
	{
		if (tokens->type == PIPE)
			return (claude->exit_code = SYNTAX_ERR, print_syntax_err("|"),
				free_cmds(cmds));
		new = create_cmd();
		if (!new)
			return (claude->exit_code = MALLOC_ERR, print_err("malloc",
					"memory exhausted"), free_cmds(cmds));
		tokens = populate_cmd(tokens, new, claude);
		if (!tokens && claude->exit_code == MALLOC_ERR)
			return (free_cmds(new), free_cmds(cmds));
		if (!tokens && claude->stop)
			return (claude->stop = 0, free_cmds(new), free_cmds(cmds));
		add_cmd(&cmds, new);
		if (tokens && tokens->type == PIPE)
			tokens = tokens->next;
	}
	return (cmds);
}
