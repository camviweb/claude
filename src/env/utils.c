/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 19:26:07 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/20 14:20:41 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	free_env(char **env)
{
	int	i;

	i = 0;
	while (env && env[i])
	{
		free(env[i]);
		i++;
	}
	free(env);
}

int	count_env(char **env)
{
	int	len;

	len = 0;
	while (env[len])
		len++;
	return (len);
}

char	**copy_env(char **env, t_claude *claude)
{
	char	**new;
	int		i;

	i = 0;
	new = malloc(sizeof(char *) * (count_env(env) + 1));
	if (!new)
	{
		claude->exit_status = MALLOC_ERR;
		print_error("malloc", "memory exhausted");
		return (NULL);
	}
	while (env[i])
	{
		new[i] = ft_strdup(env[i]);
		if (!new[i])
		{
			claude->exit_status = MALLOC_ERR;
			print_error("malloc", "memory exhausted");
			free_env(new);
			return (NULL);
		}
		i++;
	}
	new[i] = NULL;
	return (new);
}
