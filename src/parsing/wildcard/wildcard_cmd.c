/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 00:00:00 by bergun            #+#    #+#             */
/*   Updated: 2025/11/02 18:58:22 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

char	**create_single_result(char *arg, t_claude *claude)
{
	char	**result;

	result = malloc(sizeof(char *) * 2);
	if (!result)
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), NULL);
	result[0] = ft_strdup(arg);
	if (!result[0])
		return (free(result), claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), NULL);
	result[1] = NULL;
	return (result);
}

static int	expand_each_arg(char ***exp, t_cmd *cmd, t_claude *claude)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		if (has_unquoted_wildcard(cmd->argv[i]))
			exp[i] = expand_wildcard(cmd->argv[i], claude);
		else
			exp[i] = create_single_result(cmd->argv[i], claude);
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

int	has_unquoted_wildcard(char *str)
{
	int		i;
	char	quote;

	i = 0;
	quote = 0;
	while (str[i])
	{
		if (is_quote(str[i]) && !quote)
			quote = str[i];
		else if (str[i] == quote)
			quote = 0;
		else if (str[i] == '*' && !quote)
			return (1);
		i++;
	}
	return (0);
}

static int	need_wildcard_expansion(t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		if (has_unquoted_wildcard(cmd->argv[i]))
			return (1);
		i++;
	}
	return (0);
}

int	expand_wildcards_in_cmd(t_cmd *cmd, t_claude *claude)
{
	char	**old_argv;
	char	***expanded;
	int		argc;

	if (!need_wildcard_expansion(cmd))
		return (SUCCESS);
	old_argv = cmd->argv;
	argc = 0;
	while (old_argv[argc])
		argc++;
	expanded = malloc(sizeof(char **) * argc);
	if (!expanded)
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), 1);
	if (!expand_each_arg(expanded, cmd, claude))
		return (free(expanded), 1);
	if (!build_new_argv(cmd, expanded, argc, claude))
		return (free_expanded_arrays(expanded, argc), 1);
	free_expanded_arrays(expanded, argc);
	ft_free(old_argv);
	return (0);
}
