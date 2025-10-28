/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 20:47:51 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/26 18:02:32 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_valid_arg(char *arg)
{
	int	i;

	i = 0;
	if (arg[i] == '+' || arg[i] == '-')
		i++;
	if (!arg[i])
		return (0);
	while (arg[i])
	{
		if (!ft_isdigit(arg[i]))
			return (0);
		i++;
	}
	return (1);
}

int	exec_exit(t_cmd *cmd, t_claude *claude)
{
	int	code;

	if (isatty(0) && isatty(1))
		ft_putstr_fd("exit\n", 1);
	if (!cmd->argv[1])
		exit(claude->exit_code);
	else if (!is_valid_arg(cmd->argv[1]))
	{
		ft_putstr_fd("claude: exit: ", 2);
		ft_putstr_fd(cmd->argv[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		exit(2);
	}
	else if (cmd->argv[2])
	{
		print_err("exit", "too many arguments");
		return (GENERAL_ERR);
	}
	code = ft_atoi(cmd->argv[1]);
	exit(code % 256);
}
