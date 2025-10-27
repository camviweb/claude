/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_scan.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bergun <bergun@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 00:00:00 by bergun            #+#    #+#             */
/*   Updated: 2025/10/27 00:00:00 by bergun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static int	should_consider_entry(char *entry_name, char *pattern)
{
	if (ft_strcmp(entry_name, ".") == 0 || ft_strcmp(entry_name, "..") == 0)
		return (0);
	if (entry_name[0] != '.' || pattern[0] == '.')
		return (1);
	return (0);
}

int	count_matches(char *pattern)
{
	DIR				*dir;
	struct dirent	*entry;
	int				count;

	count = 0;
	dir = opendir(".");
	if (!dir)
		return (0);
	entry = readdir(dir);
	while (entry)
	{
		if (should_consider_entry(entry->d_name, pattern))
		{
			if (match_pattern(pattern, entry->d_name))
				count++;
		}
		entry = readdir(dir);
	}
	closedir(dir);
	return (count);
}

static int	add_match(char **matches, int *i, char *name, t_claude *claude)
{
	matches[*i] = ft_strdup(name);
	if (!matches[*i])
	{
		claude->exit_code = MALLOC_ERR;
		print_err("malloc", "memory exhausted");
		return (0);
	}
	(*i)++;
	return (1);
}

static int	collect_matches(DIR *dir, char **matches, char *pat, t_claude *cl)
{
	struct dirent	*entry;
	int				i;

	i = 0;
	entry = readdir(dir);
	while (entry)
	{
		if (should_consider_entry(entry->d_name, pat))
		{
			if (match_pattern(pat, entry->d_name))
			{
				if (!add_match(matches, &i, entry->d_name, cl))
					return (-1);
			}
		}
		entry = readdir(dir);
	}
	return (i);
}

char	**get_matches(char *pattern, int count, t_claude *claude)
{
	DIR		*dir;
	char	**matches;
	int		matched;

	matches = malloc(sizeof(char *) * (count + 1));
	if (!matches)
		return (claude->exit_code = MALLOC_ERR,
			print_err("malloc", "memory exhausted"), NULL);
	dir = opendir(".");
	if (!dir)
		return (free(matches), NULL);
	matched = collect_matches(dir, matches, pattern, claude);
	closedir(dir);
	if (matched < 0)
		return (ft_free(matches), NULL);
	matches[matched] = NULL;
	sort_matches(matches, matched);
	return (matches);
}
