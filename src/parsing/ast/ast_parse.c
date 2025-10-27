/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bergun <bergun@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 23:45:00 by bergun            #+#    #+#             */
/*   Updated: 2025/10/25 23:45:00 by bergun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

t_ast	*create_binary_node(t_ast *left, t_ast *right, t_token *op_pos)
{
	t_ast	*node;

	if (op_pos->type == AND)
		node = create_ast_node(AST_AND);
	else
		node = create_ast_node(AST_OR);
	if (!node)
		return (NULL);
	node->left = left;
	node->right = right;
	return (node);
}

int	handle_parse_error(t_token *left, t_token *right, t_claude *cl)
{
	free_tokens(left);
	free_tokens(right);
	cl->exit_code = MALLOC_ERR;
	print_err("malloc", "memory exhausted");
	return (1);
}

t_token	*copy_tokens_until(t_token *start, t_token *end)
{
	t_token	*head;
	t_token	*new;

	head = NULL;
	while (start && start != end)
	{
		new = create_token(start->type, start->val, start->was_single_quote);
		if (!new)
			return (free_tokens(head));
		new->was_double_quote = start->was_double_quote;
		add_token(&head, new);
		start = start->next;
	}
	return (head);
}

t_ast	*parse_pipeline(t_token *tokens, t_claude *claude)
{
	t_cmd	*cmds;
	t_ast	*node;

	if (!tokens)
		return (NULL);
	cmds = parser(tokens, claude);
	if (!cmds)
		return (NULL);
	node = create_ast_pipeline(cmds);
	if (!node)
	{
		free_cmds(cmds);
		return (NULL);
	}
	return (node);
}

t_ast	*parse_parentheses(t_token *tokens, t_claude *claude)
{
	t_token	*inner_tokens;
	t_token	*end;
	t_ast	*result;

	if (tokens->type != LPAREN)
		return (NULL);
	end = skip_to_matching_paren(tokens);
	if (!end || end->type != RPAREN)
	{
		print_syntax_err(")");
		claude->exit_code = SYNTAX_ERR;
		return (NULL);
	}
	inner_tokens = copy_tokens_until(tokens->next, end);
	if (!inner_tokens)
	{
		claude->exit_code = MALLOC_ERR;
		print_err("malloc", "memory exhausted");
		return (NULL);
	}
	result = parse_expression(inner_tokens, claude);
	free_tokens(inner_tokens);
	return (result);
}
