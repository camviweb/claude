/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 22:53:08 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/25 23:22:16 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// NOTE: has to return 1 when malloc error
// subfunctions will print the message AND set exit_code
int	cmd_expander(t_cmd *cmd, t_claude *claude)
{
	int	i;

	i = 0;
	while (cmd->argv[i])
	{
		if (!cmd->argv_s_quoted[i] && expand(&cmd->argv[i], claude))
			return (1);
		i++;
	}
	remove_empty_unquoted(cmd);
	if (cmd->infile && !cmd->infile_s_quoted && expand(&cmd->infile, claude))
		return (1);
	if (cmd->outfile && !cmd->outfile_s_quoted && expand(&cmd->outfile, claude))
		return (1);
	return (0);
}

// NOTE: has to return "-1" when malloc error
// subfunctions will print the message
int	replace_var(char *str, int i, t_expansion *ctx, t_claude *claude)
{
	char	*var_name;
	char	*var_val;

	var_name = get_var_name(str, i, claude);
	if (!var_name)
		return (-1);
	if (!var_name[0])
	{
		ctx->expanded[*(ctx->j)] = str[i];
		(*(ctx->j))++;
		return (free(var_name), i + 1);
	}
	var_val = get_var_val(var_name, claude);
	if (!var_val)
		return (free(var_name), -1);
	ft_strlcpy(ctx->expanded + *(ctx->j), var_val, ft_strlen(var_val) + 1);
	*(ctx->j) += ft_strlen(var_val);
	i += ft_strlen(var_name) + 1;
	free(var_name);
	free(var_val);
	return (i);
}

// NOTE: has to return 1 when malloc error
// subfunctions will print the message
int	populate_expanded_str(char *str, char *expanded, t_claude *claude)
{
	int			i;
	int			j;
	char		quote;
	t_expansion	ctx;

	i = 0;
	j = 0;
	quote = 0;
	ctx.expanded = expanded;
	ctx.j = &j;
	while (str[i])
	{
		if ((str[i] == '\'' || str[i] == '\"') && !quote)
			quote = str[i];
		else if (str[i] == quote)
			quote = 0;
		if (str[i] == '$' && quote != '\'')
			i = replace_var(str, i, &ctx, claude);
		else
			expanded[j++] = str[i++];
		if (i < 0)
			return (1);
	}
	expanded[j] = '\0';
	return (0);
}

// NOTE: has to return NULL when malloc error
// subfunctions will print the message
char	*expand_str(char *str, t_claude *claude)
{
	char	*expanded;
	int		new_len;

	new_len = calculate_expanded_len(str, claude);
	if (new_len < 0)
		return (NULL);
	expanded = malloc(sizeof(char) * (new_len + 1));
	if (!expanded)
		return (NULL);
	if (populate_expanded_str(str, expanded, claude))
		return (free(expanded), NULL);
	return (expanded);
}

// NOTE: has to return 1 when malloc error AND set exit code
// subfunctions will print the message
int	expand(char **str, t_claude *claude)
{
	char	*expanded;

	expanded = expand_str(*str, claude);
	if (!expanded)
		return (claude->exit_code = MALLOC_ERR, 1);
	free(*str);
	*str = expanded;
	return (0);
}
