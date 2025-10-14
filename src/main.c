/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:28:46 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/14 22:52:10 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	handle_signint(int signum)
{
	(void)signum;
	printf("\n");
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	init_claude(t_claude *claude)
{
	claude->cmds = NULL;
	claude->exit_status = 0;
}

int	main(void)
{
	char		*line;
	t_claude	claude;

	signal(SIGINT, handle_signint);
	init_claude(&claude);
	while (1)
	{
		line = readline("claude$ ");
		if (!line)
		{
			printf("exit\n");
			break ;
		}
		if (process_input(line, &claude) < 0)
		{
			free(line);
			break ;
		}
		free(line);
	}
	return (0);
}
