/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 16:50:06 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/02 19:00:14 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static int	has_quote(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (is_quote(str[i]))
			return (1);
		i++;
	}
	return (0);
}

// NOTE: has to return "-1" when malloc error
// AND subfunctions will print the message
int	calculate_wo_quote_len(char *str)
{
	int		i;
	int		len;
	char	quote;

	i = 0;
	len = 0;
	quote = 0;
	while (str[i])
	{
		if (is_quote(str[i]) && !quote)
			quote = str[i];
		else if (str[i] == quote)
			quote = 0;
		else
			len++;
		i++;
	}
	return (len);
}

// NOTE: has to return NULL when malloc error AND print the message
char	*remove_quote_from_str(char *str)
{
	char	*wo_quote;
	int		new_len;

	new_len = calculate_wo_quote_len(str);
	if (new_len < 0)
		return (NULL);
	wo_quote = malloc(sizeof(char) * (new_len + 1));
	if (!wo_quote)
		return (print_err("malloc", "memory exhausted"), NULL);
	populate_wo_quote_str(str, wo_quote);
	return (wo_quote);
}

// NOTE: has to return 1 when malloc error AND set exit code
// subfunctions will print the message
int	remove_quote(char **str, t_claude *claude)
{
	char	*wo_quote;

	wo_quote = remove_quote_from_str(*str);
	if (!wo_quote)
		return (claude->exit_code = MALLOC_ERR, 1);
	free(*str);
	*str = wo_quote;
	return (0);
}

// NOTE: has to return 1 when malloc error
// subfunctions will print the message AND set exit_code
int	quote_remover(t_cmd *cmd, t_claude *claude)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		if (has_quote(cmd->argv[i]) && remove_quote(&cmd->argv[i], claude))
			return (1);
		i++;
	}
	if (cmd->infile && has_quote(cmd->infile) && remove_quote(&cmd->infile,
			claude))
		return (1);
	if (cmd->outfile && has_quote(cmd->outfile) && remove_quote(&cmd->outfile,
			claude))
		return (1);
	if (cmd->heredoc_delim && has_quote(cmd->heredoc_delim)
		&& cmd->heredoc_quoted++ && remove_quote(&cmd->outfile, claude))
		return (1);
	return (0);
}
