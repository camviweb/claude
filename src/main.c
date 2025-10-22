/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:28:46 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/21 22:02:17 by canguyen         ###   ########.fr       */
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

int	init_claude(t_claude *claude, char **env)
{
	claude->cmds = NULL;
	claude->exit_code = 0;
	claude->env = copy_env(env, claude);
	if (!claude->env)
		return (0);
	return (1);
}

// NOTE: free_cmds useful ?
void	free_claude(t_claude *claude)
{
	if (claude->env)
		free_env(claude->env);
	if (claude->cmds)
		free_cmds(claude->cmds);
}

int	convert_exit_code(t_claude *claude)
{
	if (claude->exit_code == MALLOC_ERR)
		return (GENERAL_ERR);
	else
		return (claude->exit_code);
}

// for manual test: printf("(exit status = %d)", claude.exit_code);
// NOTE: change return value to 0 after updating tests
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
	return (free_claude(&claude), convert_exit_code(&claude));
}
