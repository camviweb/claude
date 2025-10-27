/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 19:12:58 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/27 17:49:00 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_builtin(char *cmd)
{
	if (!ft_strcmp(cmd, "pwd") || !ft_strcmp(cmd, "env") || !ft_strcmp(cmd,
			"exit") || !ft_strcmp(cmd, "echo") || !ft_strcmp(cmd, "export")
		|| !ft_strcmp(cmd, "unset") || !ft_strcmp(cmd, "cd"))
		return (1);
	return (0);
}

// TO DO: change return value
// for test : printf("in builtin\n");
int	exec_builtin(t_cmd *command, t_claude *claude)
{
	char	*cmd;

	cmd = command->argv[0];
	if (!ft_strcmp(cmd, "pwd"))
		return (exec_pwd());
	else if (!ft_strcmp(cmd, "env"))
		return (exec_env(claude));
	else if (!ft_strcmp(cmd, "exit"))
		return (exec_exit(command, claude));
	else if (!ft_strcmp(cmd, "echo"))
		return (exec_echo(command));
	else if (!ft_strcmp(cmd, "export"))
		return (exec_export(command, claude));
	else if (!ft_strcmp(cmd, "unset"))
		return (exec_unset(command, claude));
	else
		return (exec_cd(command, claude));
	return (SUCCESS);
}
