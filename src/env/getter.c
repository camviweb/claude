/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 19:16:07 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/21 21:36:54 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*get_env_val(char *var_name, t_claude *claude)
{
	int		i;
	int		len;
	char	*val;
	char	**env;

	i = 0;
	len = ft_strlen(var_name);
	env = claude->env;
	while (env[i])
	{
		if (!ft_strncmp(var_name, env[i], len) && env[i][len] == '=')
		{
			val = ft_strdup(env[i] + len + 1);
			if (!val)
				return (claude->exit_code = MALLOC_ERR, print_err("malloc",
						"memory exhausted"), NULL);
			return (val);
		}
	}
	return (NULL);
}

// NOTE: WIP
char	*get_var_val(char *var_name, t_claude *claude)
{
	if (!ft_strcmp(var_name, "?"))
		return (ft_itoa(claude->exit_code));
	return (NULL);
}

char	*get_var_name(char *str, int i);
