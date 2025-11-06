/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 23:45:00 by bergun            #+#    #+#             */
/*   Updated: 2025/11/03 19:32:08 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

// NOTE: has to return NULL when malloc error and print the message
t_ast	*create_ast_node(t_ast_type type)
{
	t_ast	*node;

	node = malloc(sizeof(t_ast));
	if (!node)
		return (print_err("malloc", "memory exhausted"), NULL);
	node->type = type;
	node->pipeline = NULL;
	node->left = NULL;
	node->right = NULL;
	return (node);
}

// NOTE: has to return NULL when malloc error
// subfunctions will print the message
t_ast	*create_ast_pipeline(t_cmd *pipeline)
{
	t_ast	*node;

	node = create_ast_node(AST_PIPELINE);
	if (!node)
		return (NULL);
	node->pipeline = pipeline;
	return (node);
}

void	free_ast(t_ast *ast)
{
	if (!ast)
		return ;
	if (ast->type == AST_PIPELINE)
		free_cmds(ast->pipeline);
	else
	{
		free_ast(ast->left);
		free_ast(ast->right);
	}
	free(ast);
}

t_token	*skip_to_matching_paren(t_token *tokens)
{
	int	depth;

	depth = 1;
	tokens = tokens->next;
	while (tokens && depth > 0)
	{
		if (tokens->type == LPAREN)
			depth++;
		else if (tokens->type == RPAREN)
			depth--;
		if (depth > 0)
			tokens = tokens->next;
	}
	return (tokens);
}

t_token	*find_operator(t_token *tokens, t_token_type op_type)
{
	t_token	*current;
	t_token	*found;
	int		depth;

	current = tokens;
	found = NULL;
	depth = 0;
	while (current)
	{
		if (current->type == LPAREN)
			depth++;
		else if (current->type == RPAREN)
			depth--;
		else if (depth == 0 && current->type == op_type)
			found = current;
		current = current->next;
	}
	return (found);
}
