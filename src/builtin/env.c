/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 20:33:42 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 20:45:17 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	exec_env(t_claude *claude)
{
	int	i;

	i = 0;
	while (claude->env[i])
	{
		printf("%s\n", claude->env[i]);
		i++;
	}
	return (SUCCESS);
}
