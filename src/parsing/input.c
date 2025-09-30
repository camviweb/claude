/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:59:01 by canguyen          #+#    #+#             */
/*   Updated: 2025/09/29 23:59:05 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	process_input(char *line)
{
	t_token	*tokens;

	if (!*line)
		return (1);
	printf("Line given: %s\n", line);
	add_history(line);
	tokens = lexer(line);
	if (!tokens)
	{
		printf("tokens undefined\n");
		return (0);
	}
	print_tokens(tokens);
	free_tokens(tokens);
	return (1);
}
