/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 23:45:00 by bergun            #+#    #+#             */
/*   Updated: 2025/11/03 19:54:01 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

// NOTE: has to return NULL when malloc error
// subfunctions will print the message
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

// NOTE: has to return NULL when malloc error and print the message
t_token	*copy_tokens_until(t_token *start, t_token *end, t_claude *claude)
{
	t_token	*head;
	t_token	*new;

	head = NULL;
	while (start && start != end)
	{
		new = create_token(start->type, start->val);
		if (!new)
			return (claude->exit_code = MALLOC_ERR, print_err("malloc",
					"memory exhausted"), free_tokens(head, NULL));
		add_token(&head, new);
		start = start->next;
	}
	return (head);
}

// NOTE: has to return NULL when malloc error and set exit code
// subfunctions will print the message
t_ast	*parse_pipeline(t_token *tokens, t_claude *claude)
{
	t_cmd	*cmds;
	t_ast	*node;

	cmds = parser(tokens, claude);
	if (!cmds)
		return (NULL);
	node = create_ast_pipeline(cmds);
	if (!node)
	{
		claude->exit_code = MALLOC_ERR;
		free_cmds(cmds);
		return (NULL);
	}
	return (node);
}

// NOTE: has to return NULL when malloc error
// subfunctions will print the message and set exit code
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
	if (tokens->next == end)
	{
		print_syntax_err(")");
		claude->exit_code = SYNTAX_ERR;
		return (NULL);
	}
	inner_tokens = copy_tokens_until(tokens->next, end, claude);
	if (!inner_tokens)
		return (NULL);
	result = parse_expression(inner_tokens, claude);
	free_tokens(inner_tokens, NULL);
	return (result);
}
