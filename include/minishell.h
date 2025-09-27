/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:28:30 by canguyen          #+#    #+#             */
/*   Updated: 2025/09/12 16:28:36 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h> // signal
# include <stdio.h>  // printf, readline
# include <stdlib.h> // malloc, free
# include <unistd.h> // write

typedef enum e_token
{
	WORD,
	PIPE,
	REDIRECT_IN,
	REDIRECT_OUT,
	APPEND,
	HEREDOC,
	QUOTE,
}					t_token_type;

typedef struct s_token
{
	t_token_type	type;
	char			*val;
}					t_token;

// ft_split.c

// utils.c
int					ft_strlen(char *str);
char				*ft_strdup(char *src);

#endif
