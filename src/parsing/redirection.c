/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 15:37:48 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/14 17:53:15 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int process_input_redirection(t_token **tokens, t_cmd *cmd)
{
    *tokens = (*tokens)->next;
    if ((*tokens)->type != WORD)
        return (0);
    cmd->infile = ft_strdup((*tokens)->val);
    return (1);
}

int process_heredoc(t_token **tokens, t_cmd *cmd);
int process_output_redirection(t_token **tokens, t_cmd *cmd);
int process_append(t_token **tokens, t_cmd *cmd);