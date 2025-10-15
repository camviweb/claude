/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 12:09:22 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/15 12:45:24 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void copy_argv(char **new_argv, t_cmd *cmd, int count)
{
    int i;

    i = 0;
    while (i < count)
    {
        new_argv[i] = cmd->argv[i];
        i++;
    }
}

int reallocate_argv(int count, char ***new_argv)
{
    *new_argv = malloc(sizeof(char *) * (count + 2));
    if (!*new_argv)
        return (0);
    return (1);
}

void    free_argv(char **argv)
{
    int i;

    i = 0;
    while (argv && argv[i])
    {
        free(argv[i]);
        i++;
    }
    free(argv);
}
