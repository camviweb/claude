/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:28:46 by canguyen          #+#    #+#             */
/*   Updated: 2025/09/12 16:28:48 by canguyen         ###   ########.fr       */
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

void init(t_claude *claude)
{
	claude->tokens = NULL;
}

int	main(void)
{
	char		*line;
	t_claude	claude;

	signal(SIGINT, handle_signint);
	init(&claude);
	while (1)
	{
		line = readline("claude$ ");
		if (!line)
		{
			printf("exit\n"); // wrap
			break ;
		}
		if (!*line)
		{
			free(line);
			continue ;
		}
		printf("Line given: %s\n", line);
		add_history(line);
		if (!lexer(claude.tokens, &line))
		{
			free(line); // wrap
			exit(1);
		}
		printf("lexer ok\n");
		print_tokens(claude.tokens);
		free(line);
	}
	return (0);
}
