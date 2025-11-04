/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_export.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 23:35:57 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/04 16:07:29 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	sort_env_var(char **env, int count)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (i < count - 1)
	{
		j = 0;
		while (j < count - i - 1)
		{
			if (ft_strcmp(env[j], env[j + 1]) > 0)
			{
				tmp = env[j];
				env[j] = env[j + 1];
				env[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

char	**sort_env(char **env, t_claude *claude)
{
	int		count;
	char	**sorted;

	sorted = copy_env(env, claude);
	if (!sorted)
		return (NULL);
	count = count_strarr(env);
	sort_env_var(sorted, count);
	return (sorted);
}

void	print_sorted_exported_var(char *var)
{
	int	i;

	i = 0;
	ft_putstr_fd("export ", 1);
	while (var[i] && var[i] != '=')
	{
		write(1, &var[i], 1);
		i++;
	}
	if (var[i] == '=')
	{
		ft_putstr_fd("=\"", 1);
		ft_putstr_fd(var + i + 1, 1);
		ft_putstr_fd("\"", 1);
	}
	ft_putstr_fd("\n", 1);
}
