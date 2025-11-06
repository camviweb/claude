/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 17:50:39 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/04 16:02:17 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	get_home_path(char **path, t_claude *claude)
{
	*path = get_env_val("HOME", claude);
	if (!(*path))
		return (MALLOC_ERR);
	if (!(*path)[0])
		return (print_err("cd", "HOME not set"), GENERAL_ERR);
	return (SUCCESS);
}

int	change_dir(char *path, char *old_pwd)
{
	if (chdir(path) < 0)
		return (print_cd_error(path), free(old_pwd), free(path), GENERAL_ERR);
	free(path);
	return (SUCCESS);
}

int	update_old_pwd(char *old_pwd, t_claude *claude)
{
	int	ret;

	ret = set_exported_var("OLDPWD", old_pwd, claude);
	if (ret)
		return (free(old_pwd), ret);
	ret = set_env_var("OLDPWD", old_pwd, claude);
	free(old_pwd);
	return (ret);
}

int	update_pwd(t_claude *claude)
{
	char	buf[PATH_MAX];

	if (!getcwd(buf, PATH_MAX))
		return (get_error("cd"), GENERAL_ERR);
	return (set_exported_var("PWD", buf, claude));
}

int	exec_cd(t_cmd *cmd, t_claude *claude)
{
	char	*old_pwd;
	char	buf[PATH_MAX];
	char	*path;
	int		ret;

	if (count_strarr(cmd->argv) > 2)
		return (print_err("cd", "too many arguments"), GENERAL_ERR);
	if (!getcwd(buf, PATH_MAX))
		return (get_error("cd"), GENERAL_ERR);
	old_pwd = ft_strdup(buf);
	if (!old_pwd)
		return (MALLOC_ERR);
	ret = get_path(&path, cmd, old_pwd, claude);
	if (ret)
		return (ret);
	if (change_dir(path, old_pwd))
		return (GENERAL_ERR);
	ret = update_old_pwd(old_pwd, claude);
	if (ret)
		return (ret);
	return (update_pwd(claude));
}
