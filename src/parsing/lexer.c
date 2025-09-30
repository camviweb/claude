/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 00:02:24 by canguyen          #+#    #+#             */
/*   Updated: 2025/09/30 18:18:44 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	add_quote(t_token **head, char *line, int i)
{
}

int	add_word(t_token **head, char *line, int i)
{
	char	*word;
	int		len;
	t_token	*new;

	len = 0;
	while (line[i + len] && !is_whitespace(line[i + len]) && \
!is_operator(line[i + len]))
		len++;
	word = ft_substr(line, i, len);
	if (!word)
		return (-1);
	new = create_token(CMD, word);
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
		new = create_token(APPEND, ">>");
	else if (line[i] == '>')
		new = create_token(OUTPUT, ">");
	else if (line[i] == '<' && line[i + 1] && line[i + 1] == '<')
		new = create_token(HEREDOC, "<<");
	else if (line[i] == '<')
		new = create_token(INPUT, "<");
	else
		new = create_token(PIPE, "|");
	if (!new)
		return (-1);
	if (ft_strlen(new->val) == 2)
		len++;
	add_token(head, new);
	return (i + len);
}

t_token	*lexer(char *line)
{
	int		i;
	t_token	*head;

	i = 0;
	head = NULL;
	while (line[i])
	{
		printf("in while with %c\n", line[i]);
		if (is_whitespace(line[i]))
			i++;
		else if (is_operator(line[i]))
			i = add_special(&head, line, i);
		else if (is_quote(line[i]))
			i = add_quote(&head, line, i);
		else
			i = add_word(&head, line, i);
		if (i == -1)
			return (free_tokens(head));
	}
	return (head);
}
