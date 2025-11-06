/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 20:47:51 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/06 11:53:36 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_valid_arg(char *arg)
{
	int	i;

	i = 0;
	if (is_overflow(arg))
		return (0);
	while ((arg[i] > 8 && arg[i] < 14) || arg[i] == 32)
		i++;
	if (arg[i] == '+' || arg[i] == '-')
		i++;
	if (!arg[i])
		return (0);
	while (arg[i] && ft_isdigit(arg[i]))
		i++;
	while ((arg[i] > 8 && arg[i] < 14) || arg[i] == 32)
		i++;
	if (arg[i] != '\0')
		return (0);
	return (1);
}

int	exec_exit(t_cmd *cmd, t_claude *claude)
{
	long long	code;

	if (isatty(0) && isatty(1))
		ft_putstr_fd("exit\n", 1);
	if (!cmd->argv[1])
	{
		code = claude->exit_code;
		free_claude(claude);
		exit (code);
	}
	else if (!is_valid_arg(cmd->argv[1]))
	{
		ft_putstr_fd("claude: exit: ", 2);
		ft_putstr_fd(cmd->argv[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		free_claude(claude);
		exit(2);
	}
	else if (cmd->argv[2])
		return (print_err("exit", "too many arguments"), GENERAL_ERR);
	code = ft_atoll(cmd->argv[1]);
	code = ((code % 256) + 256) % 256;
	free_claude(claude);
	exit(code);
}
