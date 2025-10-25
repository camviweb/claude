/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bergun <bergun@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 23:45:00 by bergun            #+#    #+#             */
/*   Updated: 2025/10/25 23:45:00 by bergun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

int	execute_pipeline_ast(t_cmd *pipeline, t_claude *claude)
{
	t_cmd	*current;
	int		exit_code;

	current = pipeline;
	while (current)
	{
		if (cmd_expander(current, claude))
			return (MALLOC_ERR);
		current = current->next;
	}
	claude->cmds = pipeline;
	exit_code = execute_pipeline(claude);
	claude->cmds = NULL;
	return (exit_code);
}

static int	execute_and(t_ast *ast, t_claude *claude)
{
	int	left_result;
	int	right_result;

	left_result = execute_ast(ast->left, claude);
	claude->exit_code = left_result;
	if (left_result != SUCCESS)
		return (left_result);
	right_result = execute_ast(ast->right, claude);
	claude->exit_code = right_result;
	return (right_result);
}

static int	execute_or(t_ast *ast, t_claude *claude)
{
	int	left_result;
	int	right_result;

	left_result = execute_ast(ast->left, claude);
	claude->exit_code = left_result;
	if (left_result == SUCCESS)
		return (left_result);
	right_result = execute_ast(ast->right, claude);
	claude->exit_code = right_result;
	return (right_result);
}

int	execute_ast(t_ast *ast, t_claude *claude)
{
	if (!ast)
		return (GENERAL_ERR);
	if (ast->type == AST_PIPELINE)
		return (execute_pipeline_ast(ast->pipeline, claude));
	else if (ast->type == AST_AND)
		return (execute_and(ast, claude));
	else if (ast->type == AST_OR)
		return (execute_or(ast, claude));
	return (GENERAL_ERR);
}
