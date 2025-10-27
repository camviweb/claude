/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bergun <bergun@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 00:00:00 by bergun            #+#    #+#             */
/*   Updated: 2025/10/27 00:00:00 by bergun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static char	**create_quoted_result(char *arg, t_claude *claude)
{
	char	**result;

	result = malloc(sizeof(char *) * 2);
	if (!result)
		return (claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), NULL);
	result[0] = ft_strdup(arg);
	if (!result[0])
		return (free(result), claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), NULL);
	result[1] = NULL;
	return (result);
}

static int	expand_each_arg(char ***exp, t_cmd *cmd, t_claude *cl, int argc)
{
	int	i;

	i = 0;
	while (i < argc)
	{
		if (!cmd->argv_s_quoted[i] && !cmd->argv_d_quoted[i])
			exp[i] = expand_wildcard(cmd->argv[i], cl);
		else
			exp[i] = create_quoted_result(cmd->argv[i], cl);
		if (!exp[i])
		{
			while (--i >= 0)
				ft_free(exp[i]);
			return (0);
		}
		i++;
	}
	return (1);
}

int	expand_wildcards_in_cmd(t_cmd *cmd, t_claude *claude)
{
	char	**old_argv;
	int		*old_sq;
	int		*old_dq;
	char	***expanded;
	int		argc;

	old_argv = cmd->argv;
	old_sq = cmd->argv_s_quoted;
	old_dq = cmd->argv_d_quoted;
	argc = 0;
	while (old_argv[argc])
		argc++;
	expanded = malloc(sizeof(char **) * argc);
	if (!expanded)
		return (claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), 1);
	if (!expand_each_arg(expanded, cmd, claude, argc))
		return (free(expanded), 1);
	if (!build_new_argv(cmd, expanded, argc, claude))
		return (free_expanded_arrays(expanded, argc), 1);
	free_expanded_arrays(expanded, argc);
	cleanup_old_argv(old_argv, old_sq, old_dq);
	return (0);
}
