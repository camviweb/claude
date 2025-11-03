/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_build.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 23:45:00 by bergun            #+#    #+#             */
/*   Updated: 2025/11/03 18:49:57 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static t_ast	*cleanup_parse(t_ast *left, t_ast *right)
{
	free_ast(left);
	free_ast(right);
	return (NULL);
}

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
	left_tokens = copy_tokens_until(tokens, op);
	if (!left_tokens)
		return (claude->exit_code = MALLOC_ERR, NULL);
	right_tokens = copy_tokens_until(op->next, NULL);
	if (!right_tokens)
		return (claude->exit_code = MALLOC_ERR, free_tokens(left_tokens, NULL),
			NULL);
	left = parse_expression(left_tokens, claude);
	right = parse_expression(right_tokens, claude);
	free_tokens(left_tokens, right_tokens);
	if (!left || !right)
		return (cleanup_parse(left, right));
	node = create_binary_node(left, right, op);
	if (!node)
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), cleanup_parse(left, right));
	return (node);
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
	if (or_pos > and_pos)
		return (or_pos);
	return (and_pos);
}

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
