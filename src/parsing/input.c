/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:59:01 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/24 15:59:21 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	count_quotes(int *sq, int *dq, int c)
{
	if (c == '\'' && *dq == 0)
	{
		if (*sq == 1)
			*sq = 0;
		else
			*sq = 1;
	}
	else if (c == '\"' && *sq == 0)
	{
		if (*dq == 1)
			*dq = 0;
		else
			*dq = 1;
	}
}

int	open_quote(char *line, t_claude *claude)
{
	int	sq;
	int	dq;
	int	i;

	sq = 0;
	dq = 0;
	i = 0;
	while (line[i])
	{
		count_quotes(&sq, &dq, line[i]);
		i++;
	}
	if (sq == 1 || dq == 1)
	{
		print_err("syntax error", "unclosed quotes");
		claude->exit_code = SYNTAX_ERR;
		return (1);
	}
	return (0);
}

// NOTE: Remove empty unquoted argv elements
void	remove_empty_unquoted(t_cmd *cmd)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (cmd->argv[i])
	{
		if (cmd->argv[i][0] != '\0' || cmd->argv_quoted[i])
		{
			cmd->argv[j] = cmd->argv[i];
			cmd->argv_s_quoted[j] = cmd->argv_s_quoted[i];
			cmd->argv_quoted[j] = cmd->argv_quoted[i];
			j++;
		}
		else
			free(cmd->argv[i]);
		i++;
	}
	cmd->argv[j] = NULL;
	cmd->argv_s_quoted[j] = 0;
	cmd->argv_quoted[j] = 0;
}

// NOTE: has to return 1 when malloc error
// subfunctions will print the message AND set exit_code
int	cmd_expander(t_cmd *cmd, t_claude *claude)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		if (!cmd->argv_s_quoted[i] && expand(&cmd->argv[i], claude))
			return (1);
		i++;
	}
	remove_empty_unquoted(cmd);
	if (cmd->infile && !cmd->infile_s_quoted && expand(&cmd->infile, claude))
		return (1);
	if (cmd->outfile && !cmd->outfile_s_quoted && expand(&cmd->outfile, claude))
		return (1);
	return (0);
}

// NOTE: has to return if malloc error AND set exit_code
// subfunctions will print the message AND set exit_code
void	handle_cmds(t_claude *claude)
{
	t_cmd	*current;

	current = claude->cmds;
	while (current)
	{
		if (cmd_expander(current, claude))
		{
			free_cmds(claude->cmds);
			claude->cmds = NULL;
			return ;
		}
		current = current->next;
	}
	claude->exit_code = execute_pipeline(claude);
	free_cmds(claude->cmds);
	claude->cmds = NULL;
}

// for debug
// print_tokens(tokens);
// print_cmds(claude->cmds);
int	process_input(char *line, t_claude *claude)
{
	t_token	*tokens;

	if (!*line)
		return (1);
	if (open_quote(line, claude))
		return (1);
	add_history(line);
	tokens = lexer(line, claude);
	if (!tokens && claude->exit_code == MALLOC_ERR)
		return (-1);
	if (!tokens)
		return (1);
	claude->cmds = parser(tokens, claude);
	free_tokens(tokens);
	if (!claude->cmds && claude->exit_code == MALLOC_ERR)
		return (-1);
	if (claude->cmds)
	{
		handle_cmds(claude);
		if (claude->exit_code == MALLOC_ERR)
			return (-1);
	}
	return (1);
}
