/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 16:28:30 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/06 13:10:27 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <dirent.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

# define SUCCESS 0
# define GENERAL_ERR 1
# define SYNTAX_ERR 2
# define MALLOC_ERR 3
# define OK 4
# define NOTFOUND_ERR 127

# ifndef PATH_MAX
#  define PATH_MAX 4096
# endif

typedef enum e_token_type
{
	INPUT,
	HEREDOC,
	OUTPUT,
	APPEND,
	PIPE,
	WORD,
	AND,
	OR,
	LPAREN,
	RPAREN,
}								t_token_type;

typedef enum e_ast_type
{
	AST_PIPELINE,
	AST_AND,
	AST_OR,
}								t_ast_type;

typedef struct s_token
{
	t_token_type				type;
	char						*val;
	struct s_token				*next;
}								t_token;

typedef struct s_cmd
{
	char						**argv;
	char						*infile;
	int							input_fd;
	char						**outfile;
	int							output_fd;
	char						*heredoc_delim;
	int							heredoc_quoted;
	int							*append;
	struct s_cmd				*next;
}								t_cmd;

typedef struct s_claude
{
	char						**env;
	char						**exported;
	t_cmd						*cmds;
	int							exit_code;
	int							stop;
}								t_claude;

typedef struct s_pipeline
{
	int							prev_fd_in;
	int							cur_fd[2];
	int							cmd_count;
	pid_t						*pids;
}								t_pipeline;

typedef struct s_expansion
{
	char						*expanded;
	int							*j;
}								t_expansion;

typedef struct s_ast
{
	t_ast_type					type;
	t_cmd						*pipeline;
	struct s_ast				*left;
	struct s_ast				*right;
}								t_ast;

// Global variable for signal handling
extern volatile sig_atomic_t	g_signal;

// cd_utils.c
void							print_cd_error(char *path);
int								get_path(char **path, t_cmd *cmd, char *old_pwd,
									t_claude *claude);

// cd.c
int								get_home_path(char **path, t_claude *claude);
int								change_dir(char *path, char *old_pwd);
int								update_old_pwd(char *old_pwd, t_claude *claude);
int								update_pwd(t_claude *claude);
int								exec_cd(t_cmd *cmd, t_claude *claude);

// echo.c
int								is_n_flag(char *str);
int								exec_echo(t_cmd *cmd);

// env_utils.c
int								find_env_var(char *name, char **env);
int								is_valid_var_name(char *name);

// env.c
int								set_env_var(char *name, char *val,
									t_claude *claude);
int								exec_env(t_claude *claude);

// exec.c
int								is_builtin(char *cmd);
int								exec_builtin(t_cmd *command, t_claude *claude);

// exit.c
int								is_valid_arg(char *arg);
int								exec_exit(t_cmd *cmd, t_claude *claude);

// export_utils.c
void							print_export_error(char *arg);
char							*create_env_var(char *name, char *val);
int								replace_in_strarr(char *new, int i,
									char ***arr);
int								add_in_strarr(char *new, char ***arr);
char							**reallocate_env_and_add(char *var, char **env);

// export.c
int								extract_var_name_and_val(char *arg,
									char **var_name, char **var_val);
int								set_exported_var(char *name, char *val,
									t_claude *claude);
int								export_argv(char *arg, t_claude *claude);
int								print_sorted_exported(char **exported,
									t_claude *claude);
int								exec_export(t_cmd *cmd, t_claude *claude);

// print_export.c
void							sort_env_var(char **env, int count);
char							**sort_env(char **env, t_claude *claude);
void							print_sorted_exported_var(char *var);

// pwd.c
int								exec_pwd(void);

// unset.c
char							**reallocate_env_and_remove(int index,
									char **env);
int								unset_env_var(char *name, t_claude *claude);
char							*create_var_name(char *name);
int								exec_unset(t_cmd *cmd, t_claude *claude);

// expand.c
int								replace_var(char *str, int i, t_expansion *ctx,
									t_claude *claude);
int								populate_expanded_str(char *str, char *expanded,
									t_claude *claude);
char							*expand_str(char *str, t_claude *claude);
int								expand(char **str, t_claude *claude);
int								has_dollar(char *str);

// getter.c
char							*get_env_val(char *var_name, t_claude *claude);
char							*get_var_val(char *var_name, t_claude *claude);
char							*get_var_name(char *str, int i,
									t_claude *claude);

// utils.c
int								count_strarr(char **arr);
char							**copy_env(char **env, t_claude *claude);
int								calculate_expanded_var_len(char *str, int i,
									int *len, t_claude *claude);
int								calculate_expanded_len(char *str,
									t_claude *claude);

// child.c
void							cleanup_child_and_exit(t_claude *claude,
									t_pipeline *ctx, int exit_code);
void							exec_child(t_cmd *cmd, int i, t_claude *claude,
									t_pipeline *ctx);
int								wait_for_children(t_pipeline *ctx);
int								setup_child_redirections(t_cmd *cmd,
									t_claude *claude);

// executable.c
char							*is_direct_executable(char *cmd,
									t_claude *claude);
char							*free_paths(char **paths);
char							*create_full_path(char *cmd, char *path);
char							*search_exec_in_paths(char *cmd, char **paths,
									t_claude *claude);
char							*find_executable(char *cmd, t_claude *claude);

// pipeline.c
int								execute_pipeline_command(t_pipeline *ctx,
									t_cmd *cmd, int i, t_claude *claude);
int								clean_fd(t_pipeline *ctx, int i);
int								execute_pipeline(t_claude *claude);

// redirection.c
int								process_heredoc_input(char *line, t_cmd *cmd,
									int in_fd, t_claude *claude);
int								read_heredoc(t_cmd *cmd, int in_fd,
									t_claude *claude);
int								handle_heredoc(t_cmd *cmd, t_claude *claude);
int								setup_input_redirection(t_cmd *cmd,
									t_claude *claude);
int								setup_output_redirection(t_cmd *cmd);

// signals.c
void							handle_sigint(int sig);
void							setup_signals(void);
void							reset_signals_for_child(void);
void							ignore_signals_in_parent(void);

// utils.c
int								count_cmds(t_cmd *cmds);
int								init_pipeline(t_pipeline *ctx, t_cmd *cmds);
int								setup_child(t_pipeline *ctx, int i);
int								reset_redirections(int stdin, int stdout);

// append.c
void							copy_intarr(int *new_arr, int *arr,
									int count);
int								reallocate_intarr(int count, int **new_arr);
int								handle_append_arr(int append, int count,
									t_cmd *cmd, t_claude *claude);

// argv.c
void							copy_strarr(char **new_arr, char **arr);
int								reallocate_strarr(int count, char ***new_arr);
void							remove_empty_unquoted(t_cmd *cmd);

// command.c
void							init_cmd(t_cmd *cmd);
t_cmd							*create_cmd(void);
void							add_cmd(t_cmd **cmd, t_cmd *new);
t_cmd							*free_cmds(t_cmd *cmds);

// input_utils.c
int								cmd_expander(t_cmd *cmd, t_claude *claude);
void							count_quotes(int *sq, int *dq, int c);
int								open_quote(char *line, t_claude *claude);
void							handle_ast(t_ast *ast, t_claude *claude);
void							handle_cmds(t_claude *claude);

// input.c
int								exec_single_command(t_claude *claude);
int								exec_cmds(t_claude *claude);
int								process_input(char *line, t_claude *claude);

// lexer_utils.c
t_token							*create_special_token(char *line, int i);
int								check_syntax(char *line, t_claude *claude);
int								has_logical_operator(t_token *tokens);

// lexer.c
int								skip_space_in_quote(char *line, int i, int len);
int								add_word(t_token **head, char *line, int i);
int								add_special(t_token **head, char *line, int i);
t_token							*lexer(char *line, t_claude *claude);

// redirection.c
t_token							*process_input_redirection(t_token *tokens,
									t_cmd *cmd, t_claude *claude);
t_token							*process_heredoc(t_token *tokens, t_cmd *cmd,
									t_claude *claude);
t_token							*process_output_redirection(t_token *tokens,
									t_cmd *cmd, t_claude *claude);
t_token							*handle_outfile_arr(t_token *tokens, int count,
									t_cmd *cmd, t_claude *claude);
t_token							*process_append(t_token *tokens, t_cmd *cmd,
									t_claude *claude);

// parser.c
t_token							*handle_redirection(t_token *tokens, t_cmd *cmd,
									t_claude *claude);
t_token							*handle_word(t_token *tokens, t_cmd *cmd,
									t_claude *claude);
t_token							*populate_cmd(t_token *tokens, t_cmd *cmd,
									t_claude *claude);
int								check_pipe(t_token *tokens);
t_cmd							*parser(t_token *tokens, t_claude *claude);

// quote_utils.c
void							populate_wo_quote_str(char *str,
									char *wo_quote);

// quote.c
int								has_quote(char *str);
int								calculate_wo_quote_len(char *str);
char							*remove_quote_from_str(char *str);
int								remove_quote(char **str, t_claude *claude);
int								quote_remover(t_cmd *cmd, t_claude *claude);

// token.c
t_token							*create_token(t_token_type type, char *val);
void							add_token(t_token **head, t_token *new);
t_token							*free_tokens(t_token *first, t_token *second);

// utils.c
void							print_tokens(t_token *head);
void							print_cmds(t_cmd *cmds);

// ast_build.c
t_ast							*parse_expression(t_token *tokens,
									t_claude *claude);

// ast_exec.c
int								execute_pipeline_ast(t_cmd *pipeline,
									t_claude *claude);
int								execute_ast(t_ast *ast, t_claude *claude);

// ast_parse.c
t_ast							*create_binary_node(t_ast *left, t_ast *right,
									t_token *op_pos);
t_token							*copy_tokens_until(t_token *start, t_token *end,
									t_claude *claude);
t_ast							*parse_pipeline(t_token *tokens,
									t_claude *claude);
t_ast							*parse_parentheses(t_token *tokens,
									t_claude *claude);

// ast_utils.c
t_ast							*create_ast_node(t_ast_type type);
t_ast							*create_ast_pipeline(t_cmd *pipeline);
void							free_ast(t_ast *ast);
t_token							*skip_to_matching_paren(t_token *tokens);
t_token							*find_operator(t_token *tokens,
									t_token_type op_type);

// wildcard_build.c
int								count_expanded_args(char ***expanded, int argc);
void							free_expanded_arrays(char ***expanded,
									int count);

// wildcard_cmd.c
char							**create_single_result(char *arg,
									t_claude *claude);
int								has_unquoted_wildcard(char *str);
int								expand_wildcards_in_cmd(t_cmd *cmd,
									t_claude *claude);

// wildcard_expand.c
char							**expand_wildcard(char *pattern,
									t_claude *claude);
int								build_new_argv(t_cmd *cmd, char ***exp,
									int argc, t_claude *claude);

// wildcard_match.c
int								match_pattern(char *pattern, char *str);
void							sort_matches(char **matches, int count);

// wildcard_scan.c
int								count_matches(char *pattern);
char							**get_matches(char *pattern, int count,
									t_claude *claude);

// cmp.c
int								ft_strcmp(const char *s1, const char *s2);
int								ft_strncmp(const char *s1, const char *s2,
									size_t n);

// convert.c
char							*ft_itoa(int n);
int								is_overflow(const char *str);
long long						ft_atoll(const char *str);

// cpy.c
size_t							ft_strlcpy(char *dst, const char *src,
									size_t size);

// error.c
void							ft_putstr_fd(char *s, int fd);
void							print_err(char *cmd, char *msg);
void							print_syntax_err(char *token);
void							get_error(char *cmd);

// ft_is.c
int								ft_isalnum(int c);
int								ft_isdigit(int c);
int								is_whitespace(char c);
int								is_operator(char c);
int								is_quote(char c);

// ft_split.c
char							**ft_free(char **new);
char							**ft_split(char const *s, char c);

// ft_strdup.c
char							*ft_strdup(char *src);

// ft_strjoin.c
char							*ft_strjoin(char const *s1, char const *s2);

// ft_strlen.c
int								ft_strlen(char *str);

// ft_substr.c
char							*ft_substr(char const *s, unsigned int start,
									size_t len);

// main.c
int								init_claude(t_claude *claude, char **env);
void							free_claude(t_claude *claude);
int								convert_exit_code(t_claude *claude);

#endif
