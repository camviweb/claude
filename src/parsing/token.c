/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 18:17:11 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/03 16:34:14 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_token	*create_token(t_token_type type, char *val)
{
	t_token	*new;

	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	new->val = ft_strdup(val);
	if (!new->val)
	{
		free(new);
		return (NULL);
	}
	new->type = type;
	new->next = NULL;
	return (new);
}

void	add_token(t_token **head, t_token *new)
{
	t_token	*current;

	if (!*head)
	{
		*head = new;
		return ;
	}
	current = *head;
	while (current->next)
		current = current->next;
	current->next = new;
}

t_token	*free_tokens(t_token *first, t_token *second)
{
	t_token	*tmp;

	while (first)
	{
		tmp = first->next;
		if (first->val)
			free(first->val);
		free(first);
		first = tmp;
	}
	while (second)
	{
		tmp = second->next;
		if (second->val)
			free(second->val);
		free(second);
		second = tmp;
	}
	return (NULL);
}
