/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 19:07:26 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 20:21:29 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	exec_pwd(void)
{
	char	buf[PATH_MAX];

	if (!getcwd(buf, PATH_MAX))
	{
		get_error("pwd");
		return (GENERAL_ERR);
	}
	ft_putstr_fd(buf, 1);
	ft_putstr_fd("\n", 1);
	return (SUCCESS);
}
