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

int	main(void)
{
	char	*line;

	signal(SIGINT, handle_signint);
	while (1)
	{
		line = readline("claude$ ");
		if (!line){
            printf("exit");
            break ;
        }
		printf("Line given: %s\n", line);
		if (!*line)
		{
			free(line);
			continue ;
		}
		add_history(line);
		free(line);
	}
	return (0);
}
