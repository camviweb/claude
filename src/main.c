/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:28:46 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/24 21:09:05 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	handle_signint(int signum)
{
	(void)signum;
	write(1, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

int	init_claude(t_claude *claude, char **env)
{
	claude->cmds = NULL;
	claude->exit_code = 0;
	claude->stop = 0;
	claude->env = copy_env(env, claude);
	if (!claude->env)
		return (0);
	return (1);
}

void	free_claude(t_claude *claude)
{
	if (claude->env)
		free_env(claude->env);
}

// TO DO: change return value to 0 or 1 if malloc error after updating tests
int	convert_exit_code(t_claude *claude)
{
	if (claude->exit_code == MALLOC_ERR)
		return (GENERAL_ERR);
	else
		return (claude->exit_code);
}

// for manual test: printf("(exit status = %d)", claude.exit_code);
int	main(int argc, char **argv, char **env)
{
	char		*line;
	t_claude	claude;

	(void)argc;
	(void)argv;
	signal(SIGINT, handle_signint);
	if (!init_claude(&claude, env))
		return (convert_exit_code(&claude));
	while (1)
	{
		line = readline("claude$ ");
		if (!line)
		{
			ft_putstr_fd("exit\n", 1);
			break ;
		}
		if (process_input(line, &claude) < 0)
		{
			free(line);
			break ;
		}
		free(line);
	}
	return (free_claude(&claude), convert_exit_code(&claude));
}
