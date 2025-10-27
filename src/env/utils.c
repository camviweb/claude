/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 19:26:07 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/27 18:52:24 by canguyen         ###   ########.fr       */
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

int	count_strarr(char **arr)
{
	int	len;

	len = 0;
	while (arr[len])
		len++;
	return (len);
}

char	**copy_env(char **env, t_claude *claude)
{
	char	**new;
	int		i;

	i = 0;
	new = malloc(sizeof(char *) * (count_strarr(env) + 1));
	if (!new)
	{
		claude->exit_code = MALLOC_ERR;
		print_err("malloc", "memory exhausted");
		return (NULL);
	}
	while (env[i])
	{
		new[i] = ft_strdup(env[i]);
		if (!new[i])
		{
			claude->exit_code = MALLOC_ERR;
			print_err("malloc", "memory exhausted");
			free_env(new);
			return (NULL);
		}
		i++;
	}
	new[i] = NULL;
	return (new);
}

// NOTE: has to return "-1" when malloc error 
// AND subfunctions will print the message
int	calculate_expanded_var_len(char *str, int i, int *len, t_claude *claude)
{
	char	*var_name;
	char	*var_val;

	var_name = get_var_name(str, i, claude);
	if (!var_name)
		return (-1);
	if (!var_name[0])
	{
		(*len)++;
		return (free(var_name), i + 1);
	}
	var_val = get_var_val(var_name, claude);
	if (!var_val)
		return (free(var_name), -1);
	*len += ft_strlen(var_val);
	i += ft_strlen(var_name) + 1;
	free(var_name);
	free(var_val);
	return (i);
}

// NOTE: has to return "-1" when malloc error
// AND subfunctions will print the message
int	calculate_expanded_len(char *str, t_claude *claude)
{
	int		i;
	int		len;
	char	quote;

	i = 0;
	len = 0;
	quote = 0;
	while (str[i])
	{
		if ((str[i] == '\'' || str[i] == '\"') && !quote)
			quote = str[i];
		else if (str[i] == quote)
			quote = 0;
		if (str[i] == '$' && quote != '\'')
			i = calculate_expanded_var_len(str, i, &len, claude);
		else
		{
			i++;
			len++;
		}
		if (i < 0)
			return (-1);
	}
	return (len);
}
