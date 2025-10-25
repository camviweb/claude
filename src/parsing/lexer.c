/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 00:02:24 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 13:44:58 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	add_quote(t_token **head, char *line, int i)
{
	int		start;
	char	*in_quote;
	int		len;
	t_token	*new;
	int		is_single_quote;

	start = i + 1;
	len = 0;
	is_single_quote = (line[i] == '\'');
	while (line[start + len] && line[start + len] != line[i])
		len++;
	if (!len)
		return (start + 1);
	in_quote = ft_substr(line, start, len);
	if (!in_quote)
		return (-1);
	new = create_token(WORD, in_quote, is_single_quote);
	free(in_quote);
	if (!new)
		return (-1);
	new->was_double_quote = !is_single_quote;
	add_token(head, new);
	return (start + len + 1);
}

int	add_word(t_token **head, char *line, int i)
{
	char	*word;
	int		len;
	t_token	*new;

	len = 0;
	while (line[i + len] && !is_whitespace(line[i + len]) && \
!is_operator(line[i + len]) && !is_quote(line[i + len]))
		len++;
	word = ft_substr(line, i, len);
	if (!word)
		return (-1);
	new = create_token(WORD, word, 0);
	free(word);
	if (!new)
		return (-1);
	add_token(head, new);
	return (i + len);
}

int	add_special(t_token **head, char *line, int i)
{
	t_token	*new;
	int		len;

	len = 1;
	if (line[i] == '>' && line[i + 1] && line[i + 1] == '>')
		new = create_token(APPEND, ">>", 0);
	else if (line[i] == '>')
		new = create_token(OUTPUT, ">", 0);
	else if (line[i] == '<' && line[i + 1] && line[i + 1] == '<')
		new = create_token(HEREDOC, "<<", 0);
	else if (line[i] == '<')
		new = create_token(INPUT, "<", 0);
	else
		new = create_token(PIPE, "|", 0);
	if (!new)
		return (-1);
	if (ft_strlen(new->val) == 2)
		len++;
	add_token(head, new);
	return (i + len);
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

t_token	*lexer(char *line, t_claude *claude)
{
	int		i;
	t_token	*head;

	i = check_syntax(line, claude);
	head = NULL;
	while (line[i])
	{
		if (is_whitespace(line[i]))
			i++;
		else if (is_quote(line[i]))
			i = add_quote(&head, line, i);
		else if (is_operator(line[i]))
			i = add_special(&head, line, i);
		else
			i = add_word(&head, line, i);
		if (i == -1)
		{
			claude->exit_code = MALLOC_ERR;
			print_err("malloc", "memory exhausted");
			return (free_tokens(head));
		}
	}
	return (head);
}
