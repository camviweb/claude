/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 15:00:11 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/04 16:07:28 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_export_error(char *arg)
{
	ft_putstr_fd("claude: export: `", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
}

char	*create_env_var(char *name, char *val)
{
	char	*new;
	char	*tmp;

	if (!val)
		return (ft_strdup(name));
	tmp = ft_strjoin(name, "=");
	if (!tmp)
		return (NULL);
	new = ft_strjoin(tmp, val);
	free(tmp);
	return (new);
}

int	replace_in_strarr(char *new, int i, char ***arr)
{
	free((*arr)[i]);
	(*arr)[i] = new;
	return (SUCCESS);
}

int	add_in_strarr(char *new, char ***arr)
{
	char	**new_env;

	new_env = reallocate_env_and_add(new, *arr);
	if (!new_env)
		return (free(new), MALLOC_ERR);
	free(new);
	(*arr) = new_env;
	return (SUCCESS);
}

char	**reallocate_env_and_add(char *var, char **env)
{
	char	**new;
	int		i;
	int		count;

	i = 0;
	count = count_strarr(env);
	new = malloc(sizeof(char *) * (count + 2));
	if (!new)
	{
		print_err("malloc", "memory exhausted");
		return (NULL);
	}
	while (env[i])
	{
		new[i] = env[i];
		i++;
	}
	new[i] = ft_strdup(var);
	if (!new[i])
		return (ft_free(new), NULL);
	new[i + 1] = NULL;
	free(env);
	return (new);
}
