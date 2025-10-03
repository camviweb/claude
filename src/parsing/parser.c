/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 18:04:11 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/02 18:29:36 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_token *populate_cmd(t_token *tokens, t_cmd *cmd)
{
    while (tokens && tokens->type != PIPE)
    {
        if (tokens->type == INPUT || tokens->type == OUTPUT || tokens->type == APPEND || tokens->type == HEREDOC)
            tokens = handle_redirection(cmd); // to see
        else
        {
            add_arg(cmd);
            tokens = tokens->next;   
        }
    }
    return (tokens);
}

t_cmd   *parser(t_token *tokens)
{
    t_cmd   *cmds;
    t_cmd   *new;

    cmds = NULL;
    while (tokens)
    {
        new = create_cmd();
        if (!new)
            return (NULL);
        tokens = populate_cmd(tokens, cmd);
        add_command(&cmds, cmd);
        if (tokens)
            tokens = tokens->next;
    }
    
    return (cmds);
}