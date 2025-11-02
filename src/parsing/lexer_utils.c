/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 23:45:00 by bergun            #+#    #+#             */
/*   Updated: 2025/11/02 18:26:28 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_token	*create_redirect_token(char *line, int i)
{
	if (line[i] == '>' && line[i + 1] && line[i + 1] == '>')
		return (create_token(APPEND, ">>"));
	else if (line[i] == '>')
		return (create_token(OUTPUT, ">"));
	else if (line[i] == '<' && line[i + 1] && line[i + 1] == '<')
		return (create_token(HEREDOC, "<<"));
	else if (line[i] == '<')
		return (create_token(INPUT, "<"));
	return (NULL);
}

t_token	*create_logic_token(char *line, int i)
{
	if (line[i] == '&' && line[i + 1] && line[i + 1] == '&')
		return (create_token(AND, "&&"));
	else if (line[i] == '|' && line[i + 1] && line[i + 1] == '|')
		return (create_token(OR, "||"));
	else if (line[i] == '|')
		return (create_token(PIPE, "|"));
	else if (line[i] == '(')
		return (create_token(LPAREN, "("));
	else if (line[i] == ')')
		return (create_token(RPAREN, ")"));
	return (NULL);
}

int	check_syntax(char *line, t_claude *claude)
{
	int	i;

	i = 0;
	if (ft_strlen(line) == 1 && line[i] == '!')
	{
		claude->exit_code = GENERAL_ERR;
		return (i + 1);
	}
	while (line[i] && (line[i] == '#' || line[i] == ':'))
		i++;
	return (i);
}

int	has_logical_operators(t_token *tokens)
{
	t_token	*current;

	current = tokens;
	while (current)
	{
		if (current->type == AND || current->type == OR
			|| current->type == LPAREN || current->type == RPAREN)
			return (1);
		current = current->next;
	}
	return (0);
}
