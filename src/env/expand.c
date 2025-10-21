/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 22:53:08 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/21 11:01:23 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*expand_str(char *str, t_claude *claude);

void	expand(char **str, t_claude *claude)
{
	char *expanded;

	expanded = expand_str(*str, claude);
	if (!expanded)
		return (claude->exit_code = MALLOC_ERR, 1);
	free(*str);
	*str = expanded;
	return (0);
}