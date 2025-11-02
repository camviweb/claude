/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 00:02:24 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/02 12:29:22 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	skip_space_in_quote(char *line, int i, int len)
{
	char	quote;
	
	quote = line[i + len];
	len++;
	while (line[i + len] && line[i + len] != quote)
		len++;
	return (len);
}

int	add_word(t_token **head, char *line, int i)
{
	char	*word;
	int		len;
	t_token	*new;

	len = 0;
	while (line[i + len] && !is_whitespace(line[i + len]) && \
!is_operator(line[i + len]))
	{
		if (is_quote(line[i + len]))
			len = skip_space_in_quote(line, i, len);
		len++;
	}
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
	new = create_redirect_token(line, i);
	if (!new)
		new = create_logic_token(line, i);
	if (!new)
		return (-1);
	if (ft_strlen(new->val) == 2)
		len++;
	add_token(head, new);
	return (i + len);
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
