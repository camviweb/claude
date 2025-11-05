/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_build.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 23:45:00 by bergun            #+#    #+#             */
/*   Updated: 2025/11/03 19:42:37 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static t_ast	*cleanup_parse(t_ast *left, t_ast *right)
{
	free_ast(left);
	free_ast(right);
	return (NULL);
}

// NOTE: has to return NULL when malloc error and set exit code
// subfunctions will print the message and set exit code
static t_ast	*parse_with_operator(t_token *tokens, t_token *op,
		t_claude *claude)
{
	t_token	*left_tokens;
	t_token	*right_tokens;
	t_ast	*left;
	t_ast	*right;
	t_ast	*node;

	if (tokens == op || !op->next)
		return (claude->exit_code = SYNTAX_ERR, print_syntax_err(op->val),
			NULL);
	left_tokens = copy_tokens_until(tokens, op, claude);
	if (!left_tokens)
		return (NULL);
	right_tokens = copy_tokens_until(op->next, NULL, claude);
	if (!right_tokens)
		return (free_tokens(left_tokens, NULL), NULL);
	left = parse_expression(left_tokens, claude);
	right = parse_expression(right_tokens, claude);
	free_tokens(left_tokens, right_tokens);
	if (!left || !right)
		return (cleanup_parse(left, right));
	node = create_binary_node(left, right, op);
	if (!node)
		return (claude->exit_code = MALLOC_ERR, cleanup_parse(left, right));
	return (node);
}

static int	comes_after(t_token *first, t_token *second)
{
	t_token	*current;

	current = first;
	while (current)
	{
		if (current == second)
			return (1);
		current = current->next;
	}
	return (0);
}

static t_token	*find_logical_op(t_token *tokens)
{
	t_token	*or_pos;
	t_token	*and_pos;

	or_pos = find_operator(tokens, OR);
	and_pos = find_operator(tokens, AND);
	if (!or_pos && !and_pos)
		return (NULL);
	if (!or_pos)
		return (and_pos);
	if (!and_pos)
		return (or_pos);
	if (comes_after(and_pos, or_pos))
		return (or_pos);
	return (and_pos);
}

// NOTE: has to return NULL when malloc error
// subfunctions will print the message and set exit code
t_ast	*parse_expression(t_token *tokens, t_claude *claude)
{
	t_token	*op_pos;

	if (tokens->type == LPAREN)
	{
		op_pos = skip_to_matching_paren(tokens);
		if (!op_pos || !op_pos->next)
			return (parse_parentheses(tokens, claude));
	}
	op_pos = find_logical_op(tokens);
	if (!op_pos)
	{
		if (tokens->type == LPAREN)
			return (parse_parentheses(tokens, claude));
		return (parse_pipeline(tokens, claude));
	}
	return (parse_with_operator(tokens, op_pos, claude));
}
