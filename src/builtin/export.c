/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 11:20:11 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/04 16:07:51 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	extract_var_name_and_val(char *arg, char **var_name, char **var_val)
{
	int	i;

	i = 0;
	while (arg[i] && arg[i] != '=')
		i++;
	*var_name = ft_substr(arg, 0, i);
	if (!*var_name)
		return (print_err("malloc", "memory exhausted"), MALLOC_ERR);
	if (!is_valid_var_name(*var_name))
		return (print_export_error(arg), free(*var_name), GENERAL_ERR);
	if (!arg[i])
	{
		*var_val = NULL;
		return (OK);
	}
	*var_val = ft_strdup(arg + i + 1);
	if (!*var_val)
		return (free(*var_name), print_err("malloc", "memory exhausted"),
			MALLOC_ERR);
	return (OK);
}

int	set_exported_var(char *name, char *val, t_claude *claude)
{
	char	*new;
	int		i;

	new = create_env_var(name, val);
	if (!new)
		return (MALLOC_ERR);
	i = find_env_var(name, claude->exported);
	if (i >= 0)
		return (replace_in_strarr(new, i, &claude->exported));
	return (add_in_strarr(new, &claude->exported));
}

int	export_argv(char *arg, t_claude *claude)
{
	char	*var_name;
	char	*var_val;
	int		ret;

	ret = extract_var_name_and_val(arg, &var_name, &var_val);
	if (ret != OK)
		return (ret);
	ret = set_exported_var(var_name, var_val, claude);
	if (ret)
	{
		if (var_val)
			free(var_val);
		return (free(var_name), ret);
	}
	ret = set_env_var(var_name, var_val, claude);
	free(var_name);
	if (var_val)
		free(var_val);
	return (ret);
}

int	print_sorted_exported(char **exported, t_claude *claude)
{
	char	**sorted;
	int		i;

	i = 0;
	sorted = sort_env(exported, claude);
	if (!sorted)
		return (MALLOC_ERR);
	while (sorted[i])
	{
		print_sorted_exported_var(sorted[i]);
		i++;
	}
	ft_free(sorted);
	return (SUCCESS);
}

int	exec_export(t_cmd *cmd, t_claude *claude)
{
	int	i;
	int	ret;
	int	status;

	i = 1;
	ret = SUCCESS;
	if (!cmd->argv[1])
		return (print_sorted_exported(claude->exported, claude));
	while (cmd->argv[i])
	{
		status = export_argv(cmd->argv[i], claude);
		if (status == MALLOC_ERR)
			return (status);
		else if (status)
			ret = GENERAL_ERR;
		i++;
	}
	return (ret);
}
