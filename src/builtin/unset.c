/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 16:30:27 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/05 14:52:10 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	**reallocate_env_and_remove(int index, char **env)
{
	char	**new;
	int		i;
	int		j;
	int		count;

	i = 0;
	j = 0;
	count = count_strarr(env);
	new = malloc(sizeof(char *) * count);
	if (!new)
		return (print_err("malloc", "memory exhausted"), NULL);
	while (env[i])
	{
		if (i != index)
			new[j++] = env[i];
		else
			free(env[i]);
		i++;
	}
	new[j] = NULL;
	free(env);
	return (new);
}

int	unset_env_var(char *name, t_claude *claude)
{
	int		i;
	char	**new;

	i = find_env_var(name, claude->env);
	if (i >= 0)
	{
		new = reallocate_env_and_remove(i, claude->env);
		if (!new)
			return (MALLOC_ERR);
		claude->env = new;
	}
	i = find_env_var(name, claude->exported);
	if (i >= 0)
	{
		new = reallocate_env_and_remove(i, claude->exported);
		if (!new)
			return (MALLOC_ERR);
		claude->exported = new;
	}
	return (SUCCESS);
}

int	exec_unset(t_cmd *cmd, t_claude *claude)
{
	int		i;

	i = 1;
	while (cmd->argv[i])
	{
		if (!is_valid_var_name(cmd->argv[i]))
		{
			i++;
			continue ;
		}
		if (unset_env_var(cmd->argv[i], claude))
			return (MALLOC_ERR);
		i++;
	}
	return (SUCCESS);
}
