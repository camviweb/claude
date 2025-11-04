/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 20:33:42 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/04 16:07:27 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	set_env_var(char *name, char *val, t_claude *claude)
{
	char	*new;
	int		i;

	if (!val)
		return (SUCCESS);
	new = create_env_var(name, val);
	if (!new)
		return (MALLOC_ERR);
	i = find_env_var(name, claude->env);
	if (i >= 0)
		return (replace_in_strarr(new, i, &claude->env));
	return (add_in_strarr(new, &claude->exported));
}

int	exec_env(t_claude *claude)
{
	int	i;

	i = 0;
	while (claude->env[i])
	{
		write(1, claude->env[i], ft_strlen(claude->env[i]));
		write(1, "\n", 1);
		i++;
	}
	return (SUCCESS);
}
