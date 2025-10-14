/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:28:30 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/14 17:54:16 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h> // signal
# include <stdio.h>  // printf, readline
# include <stdlib.h> // malloc, free, exit
# include <unistd.h> // write

typedef enum e_token_type
{
	INPUT,
	HEREDOC,
	OUTPUT,
	APPEND,
	PIPE,
	WORD,
}					t_token_type;

typedef struct s_token
{
	t_token_type	type;
	char			*val;
	int				was_single_quote;
	struct s_token	*next;
}					t_token;

typedef struct s_cmd
{
	char			**argv;
	char			*infile;
	int				input_fd;
	char			*outfile;
	int				output_fd;
	struct s_cmd	*next;
}					t_cmd;

// typedef struct s_claude
// {
// 	t_token			*tokens;
// }					t_claude;

// command.c
void				init_cmd(t_cmd *cmd);
t_cmd				*create_cmd(void);
void				add_cmd(t_cmd **cmd, t_cmd *new);
void				free_cmd_argv(t_cmd *cmd);
t_cmd				*free_cmds(t_cmd *cmds);

// input.c
void				count_quotes(int *sq, int *dq, int c);
int					open_quote(char *line);
int					process_input(char *line);

// lexer.c
int					add_quote(t_token **head, char *line, int i);
int					add_special(t_token **head, char *line, int i);
int					add_word(t_token **head, char *line, int i);
t_token				*lexer(char *line);

// redirection.c
int					process_input_redirection(t_token **tokens, t_cmd *cmd);

// parser.c
int					handle_redirection(t_token **tokens, t_cmd *cmd);
t_token				*populate_cmd(t_token **tokens, t_cmd *cmd, int *error);
t_cmd				*parser(t_token **tokens);

// token.c
t_token				*create_token(t_token_type type, char *val,
						int was_single_quote);
void				add_token(t_token **head, t_token *new);
t_token				*free_tokens(t_token *head);

// utils.c
int					is_whitespace(char c);
int					is_operator(char c);
int					is_quote(char c);
void				print_tokens(t_token *head);

// ft_split.c
char				**ft_free(char **new);
char				**ft_split(char const *s, char c);

// ft_strdup.c
char				*ft_strdup(char *src);

// ft_strlen.c
int					ft_strlen(char *str);

// ft_strncmp.c
int					ft_strncmp(const char *s1, const char *s2, size_t n);

// ft_substr.c
char				*ft_substr(char const *s, unsigned int start, size_t len);

#endif
