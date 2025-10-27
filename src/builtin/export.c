/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 11:20:11 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/28 00:34:24 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	extract_var_name_and_val(char *arg, char **var_name, char **var_val)
{
	int	i;

	i = 0;
	while (arg[i] && arg[i] != '=')
		i++;
	if (!arg[i])
		return (SUCCESS);
	*var_name = ft_substr(arg, 0, i);
	if (!*var_name)
		return (print_err("malloc", "memory exhausted"), MALLOC_ERR);
	if (!is_valid_var_name(*var_name))
		return (print_export_error(arg), free(*var_name), GENERAL_ERR);
	*var_val = ft_strdup(arg + i + 1);
	if (!*var_val)
		return (free(*var_name), print_err("malloc", "memory exhausted"),
			MALLOC_ERR);
	return (OK);
}

int	set_env_var(char *name, char *val, t_claude *claude)
{
	char	*new;
	int		i;

	new = create_env_var(name, val);
	if (!new)
		return (MALLOC_ERR);
	i = find_env_var(name, claude->env);
	if (i >= 0)
		return (replace_env_var(new, i, claude));
	return (add_env_var(new, claude));
}

int	export_argv(char *arg, t_claude *claude)
{
	char	*var_name;
	char	*var_val;
	int		ret;

	ret = extract_var_name_and_val(arg, &var_name, &var_val);
	if (ret != OK)
		return (ret);
	ret = set_env_var(var_name, var_val, claude);
	free(var_name);
	free(var_val);
	return (ret);
}

int	print_sorted_env(char **env, t_claude *claude)
{
	char	**sorted;
	int		i;

	i = 0;
	sorted = sort_env(env, claude);
	if (!sorted)
		return (MALLOC_ERR);
	while (sorted[i])
	{
		print_sorted_env_var(sorted[i]);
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
		return (print_sorted_env(claude->env, claude));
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
