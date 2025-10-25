/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 19:12:58 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 20:22:13 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_builtin(char *cmd)
{
	if (!ft_strcmp(cmd, "pwd"))
		return (1);
	return (0);
}

// TO DO: change return value
// for test : printf("in builtin\n");
int	exec_builtin(t_cmd *command, t_claude *claude)
{
	char	*cmd;

	(void)claude;
	cmd = command->argv[0];
	if (!ft_strcmp(cmd, "pwd"))
		return (exec_pwd());
	return (SUCCESS);
}
