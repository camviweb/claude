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

#include "minishell.h"

void	handle_signint(int signum)
{
	(void)signum;
	printf("\n");
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

t_token *lexer(char *line)
{
	
}

int	main(void)
{
	char	*line;
	t_token* tokens;

	signal(SIGINT, handle_signint);
	while (1)
	{
		line = readline("claude$ ");
		if (!line)
		{
			printf("exit\n");
			break ;
		}
		if (!*line)
		{
			free(line);
			continue ;
		}
		printf("Line given: %s\n", line);
		add_history(line);
		tokens = lexer(line);
		free(line);
	}
	return (0);
}
