/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:21:11 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/15 20:02:35 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	execute_cmds(t_claude *claude)
{
	t_cmd	*current;
	pid_t	pid;
	int		status;

	current = claude->cmds;
	pid = fork();
	if (pid < 0)
	{
		return (GENERAL_ERR);
	}
	if (pid == 0)
	{
		execve(current->argv[0], current->argv, claude->env);
	}
	waitpid(pid, &status, 0);
	return (0);
}
