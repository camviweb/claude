/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 22:53:08 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/21 21:45:57 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// TODO: catch malloc error of getter 
int	calculate_expanded_var_len(char *str, int i, int *len, t_claude *claude)
{
	char	*var_name;
	char	*var_val;

	var_name = get_var_name(str, i);
	var_val = get_var_val(var_name, claude);
	*len += ft_strlen(var_val);
	i += ft_strlen(var_name) + 1;
	free(var_name);
	free(var_val);
	return (i);
}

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
	}
	return (len);
}

char	*expand_str(char *str, t_claude *claude)
{
	char	*expanded;
	int		new_len;

	new_len = calculate_expanded_len(str, shell);
	expanded = malloc(sizeof(char) * (new_len + 1));
	if (!expanded)
		return (NULL);
	return (expanded);
}

int	expand(char **str, t_claude *claude)
{
	char	*expanded;

	expanded = expand_str(*str, claude);
	if (!expanded)
		return (claude->exit_code = MALLOC_ERR, 1);
	free(*str);
	*str = expanded;
	return (0);
}
