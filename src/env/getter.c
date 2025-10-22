/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 19:16:07 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/22 12:10:08 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// NOTE: has to return NULL when malloc error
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
				return (NULL);
			return (val);
		}
		i++;
	}
	return (ft_strdup(""));
}

// NOTE: has to return NULL when malloc error AND print the message
char	*get_var_val(char *var_name, t_claude *claude)
{
	char	*val;

	if (!ft_strcmp(var_name, "?"))
		val = ft_itoa(claude->exit_code);
	else
		val = get_env_val(var_name, claude);
	if (!val)
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), NULL);
	return (val);
}

int	ft_isalnum(int c)
{
	if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a'
			&& c <= 'z'))
		return (1);
	return (0);
}

// NOTE: has to return NULL when malloc error AND print the message
char	*get_var_name(char *str, int i, t_claude *claude)
{
	int		start;
	int		len;
	char	*var_name;

	start = i + 1;
	len = 0;
	if (str[start] == '?')
	{
		var_name = ft_strdup("?");
		if (!var_name)
			return (claude->exit_code = MALLOC_ERR, print_err("malloc",
					"memory exhausted"), NULL);
		return (var_name);
	}
	while (str[start + len] && (ft_isalnum(str[start + len]) || \
str[start + len] == '_'))
		len++;
	var_name = ft_substr(str, start, len);
	if (!var_name)
		return (claude->exit_code = MALLOC_ERR, print_err("malloc",
				"memory exhausted"), NULL);
	return (var_name);
}
